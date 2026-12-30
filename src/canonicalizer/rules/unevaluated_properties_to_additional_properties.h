class UnevaluatedPropertiesToAdditionalProperties final
    : public SchemaTransformRule {
public:
  using reframe_after_transform = std::true_type;

  UnevaluatedPropertiesToAdditionalProperties()
      : SchemaTransformRule{"unevaluated_properties_to_additional_properties"} {
  }

  [[nodiscard]] auto condition(
      const sourcemeta::core::JSON &schema, const sourcemeta::core::JSON &root,
      const sourcemeta::core::SchemaVocabularies &vocabularies,
      const sourcemeta::core::SchemaFrame &frame,
      const sourcemeta::core::SchemaFrame::Location &location,
      const sourcemeta::core::SchemaWalker &walker,
      const sourcemeta::core::SchemaResolver &resolver) const -> bool override {
    ONLY_CONTINUE_IF(
        vocabularies.contains_any(
            {SchemaVocabularies::Known::JSON_SCHEMA_2020_12_UNEVALUATED,
             SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR}) &&
        schema.is_object() && schema.defines("unevaluatedProperties"));

    this->properties_.clear();
    this->patterns_.clear();
    this->witnesses_.clear();
    this->universe_.clear();
    this->drops_ = false;

    // `additionalProperties` speaks for the members that the `properties` and
    // `patternProperties` of the same schema object leave over, while
    // `unevaluatedProperties` speaks for the members that nothing in the
    // dynamic scope evaluated. The rename is sound exactly when everything
    // that evaluates a member can be restated in this one schema object, and
    // naming a member in `properties` with nothing to say about it is what
    // restates it: the entry states the annotation precisely when the member
    // is there, which is precisely when the original stated it
    std::vector<sourcemeta::core::Pointer> branching;
    const auto coverage{property_coverage_of(
        root, frame, walker, resolver, location, false, {}, &branching,
        sourcemeta::core::to_pointer(location.pointer))};
    ONLY_CONTINUE_IF(coverage.has_value());

    static const sourcemeta::core::JSON::String KEYWORD{
        "unevaluatedProperties"};

    // The keyword asks nothing of an instance whose every member is evaluated
    // already, and nothing of one that is never an object, so what it holds is
    // all it has left to lose
    if (coverage.value().every ||
        !type_admits(schema, walker, vocabularies, "object")) {
      // Taking the keyword away takes its subschema with it, so anything that
      // reaches inside would be left naming a place that is gone
      ONLY_CONTINUE_IF(!frame.has_references_through(
          location.pointer,
          sourcemeta::core::WeakPointer::Token{std::cref(KEYWORD)}));
      this->drops_ = true;
      return true;
    }

    this->coverage_ = coverage.value();

    if (!branching.empty()) {
      // The keyword goes away from here and comes back once for every member
      // it could have spoken about, so nothing may be naming what it holds,
      // and what it holds may not declare a name of its own
      ONLY_CONTINUE_IF(!frame.has_references_through(
          location.pointer,
          sourcemeta::core::WeakPointer::Token{std::cref(KEYWORD)}));
      ONLY_CONTINUE_IF(!declares_identifier_within(
          frame, sourcemeta::core::to_weak_pointer(
                     sourcemeta::core::to_pointer(location.pointer)
                         .concat(sourcemeta::core::Pointer{KEYWORD}))));

      ONLY_CONTINUE_IF(collect_property_witnesses(
          root, frame, walker, resolver, branching, {}, location, {},
          this->witnesses_, this->coverage_));

      // A pattern answers for every member it matches at once, which no run of
      // names can spell, but naming a member keeps it clear of what reads the
      // members nothing names, so the only members a pattern is still left to
      // answer for are those. Those are exactly the members the obligation
      // hands to the subschema, so a pattern is asked about there instead: it
      // is padded in while the branch holds and left out while it does not.
      // Patterns answered for by different branches each take their own
      // reading, and a member one of them reaches is answered for as soon as
      // any branch carrying it holds, so the readings are offered together
      // rather than conjoined
      this->pattern_groups_.clear();
      this->pattern_answers_.clear();
      this->independent_patterns_.clear();
      for (const auto &witness : this->witnesses_) {
        if (witness.coverage.every) {
          continue;
        }

        for (const auto &pattern : witness.coverage.patterns) {
          // What this schema object states itself it states whichever branch
          // holds, so a branch restating it leaves nothing to answer for
          if (this->coverage_.patterns.contains(pattern)) {
            continue;
          }

          std::vector<std::size_t> carriers;
          for (std::size_t index = 0; index < this->witnesses_.size();
               index += 1) {
            const auto &alternative{this->witnesses_.at(index).coverage};
            if (!alternative.every && alternative.patterns.contains(pattern)) {
              carriers.push_back(index);
            }
          }

          this->pattern_groups_[std::move(carriers)].insert(pattern);
        }
      }

      this->universe_.clear();
      for (const auto &witness : this->witnesses_) {
        if (witness.coverage.every) {
          continue;
        }

        for (const auto &name : witness.coverage.names) {
          if (this->coverage_.names.contains(name)) {
            continue;
          }

          // A member this schema object matches by a pattern of its own is
          // evaluated whichever branch holds, so the keyword never speaks
          // about it and no branch answers for it
          const auto stated{
              patterns_match_name(this->coverage_.patterns, name)};
          ONLY_CONTINUE_IF(stated.has_value());
          if (!stated.value()) {
            this->universe_.insert(name);
          }
        }
      }

      // A branch covering a member through a pattern covers it as much as one
      // naming it does, so the two answers are given together. Whether they
      // are is read off the expression here, and an expression that cannot be
      // read either way answers nothing
      for (const auto &group : this->pattern_groups_) {
        for (const auto &pattern : group.second) {
          for (const auto &name : this->universe_) {
            const auto matches{
                sourcemeta::core::matches_if_valid(pattern, name)};
            ONLY_CONTINUE_IF(matches.has_value() &&
                             matches.value() !=
                                 sourcemeta::core::RegexMatchResult::Exhausted);
            if (matches.value() != sourcemeta::core::RegexMatchResult::Match) {
              continue;
            }

            auto &answering{this->pattern_answers_[name]};
            for (const auto index : group.first) {
              if (!std::ranges::contains(answering, index)) {
                answering.push_back(index);
              }
            }
          }
        }
      }

      // A pattern that can share no member with any other answers for its
      // members by itself, so it is stated beside them instead of multiplying
      // the readings. Which patterns those are is read off the whole set
      // before any of them is taken out, since taking one out would hide it
      // from the ones read after it
      std::map<sourcemeta::core::JSON::String, std::vector<std::size_t>> alone;
      for (const auto &group : this->pattern_groups_) {
        for (const auto &pattern : group.second) {
          if (this->stands_alone(pattern, group.first)) {
            alone.emplace(pattern, group.first);
          }
        }
      }

      for (const auto &entry : alone) {
        const auto group{this->pattern_groups_.find(entry.second)};
        group->second.erase(entry.first);
        if (group->second.empty()) {
          this->pattern_groups_.erase(group);
        }
      }

      this->independent_patterns_ = std::move(alone);

      // Branches that all cover every member leave the keyword nothing to say
      // whichever of them holds, so it goes the way one with nothing to lose
      // goes. What reaches inside it was turned down above
      if (this->coverage_.every) {
        this->witnesses_.clear();
        this->drops_ = true;
        return true;
      }

      // Branches that cover the same members tell none of them apart, so there
      // is nothing to ask member by member and what the branches cover has
      // already widened the coverage. What is left is the plain restatement,
      // which is where the padding gets written
      if (!this->witnesses_.empty()) {
        return true;
      }
    }

    const auto *properties{schema.try_at("properties")};
    ONLY_CONTINUE_IF(properties == nullptr || properties->is_object());
    const auto *pattern_properties{schema.try_at("patternProperties")};
    ONLY_CONTINUE_IF(pattern_properties == nullptr ||
                     pattern_properties->is_object());

    // We are going to write into `additionalProperties`, so a sibling of that
    // name has to keep us away. A sibling `unevaluatedItems` does not: it
    // consumes the annotations that decide which *items* are evaluated, and
    // neither merging property names into `properties` nor renaming
    // `unevaluatedProperties` changes any of those. Each of the two
    // annotation-dependent keywords is eliminated against its own evaluated
    // set, so converting one of them here leaves the other meaning what it
    // always meant
    ONLY_CONTINUE_IF(!schema.defines("additionalProperties"));

    // What this schema object already states needs no restating, since the
    // `additionalProperties` going in sits beside it and reads it. The rest
    // has to be written in, a name at a time and a pattern at a time. A
    // pattern is carried over as the string it is spelled with, which states
    // the annotation for exactly the members the one it came from stated it
    // for, whatever the expression turns out to match
    for (const auto &name : this->coverage_.names) {
      if (properties == nullptr || !properties->defines(name)) {
        this->properties_.emplace_back(name);
      }
    }

    for (const auto &pattern : this->coverage_.patterns) {
      if (pattern_properties == nullptr ||
          !pattern_properties->defines(pattern)) {
        this->patterns_.emplace_back(pattern);
      }
    }

    return true;
  }

  auto transform(sourcemeta::core::JSON &schema) const -> void override {
    if (this->drops_) {
      schema.erase("unevaluatedProperties");
      return;
    }

    if (!this->witnesses_.empty()) {
      this->ask_member_by_member(schema);
      return;
    }

    if (!this->properties_.empty()) {
      schema.assign_if_missing("properties",
                               sourcemeta::core::JSON::make_object());
      for (const auto &property : this->properties_) {
        schema.at("properties").assign(property, sourcemeta::core::JSON{true});
      }
    }

    if (!this->patterns_.empty()) {
      schema.assign_if_missing("patternProperties",
                               sourcemeta::core::JSON::make_object());
      for (const auto &pattern : this->patterns_) {
        schema.at("patternProperties")
            .assign(pattern, sourcemeta::core::JSON{true});
      }
    }

    schema.rename("unevaluatedProperties", "additionalProperties");
  }

  [[nodiscard]] auto rereference(const std::string_view,
                                 const sourcemeta::core::Pointer &,
                                 const sourcemeta::core::Pointer &target,
                                 const sourcemeta::core::Pointer &current) const
      -> std::optional<sourcemeta::core::Pointer> override {
    // Nothing moves when the question is asked member by member: the branches
    // stay where they stand and every copy is made beside them
    if (this->drops_ || !this->witnesses_.empty()) {
      return std::nullopt;
    }

    return target.rebase(current.concat("unevaluatedProperties"),
                         current.concat("additionalProperties"));
  }

private:
  // Whether each member is evaluated is a question about one name at a time,
  // and a name is covered when any of the schemas that could cover it holds.
  // That is a disjunction, so each member takes one `anyOf` of its own and the
  // branches stay where they are, which is what keeps this from growing with
  // the product of the sets of branches rather than their sum
  auto ask_member_by_member(sourcemeta::core::JSON &schema) const -> void {
    const auto subschema{schema.at("unevaluatedProperties")};

    // Members that the same schemas answer for are asked about together: the
    // disjunction they share holds for all of them at once or for none, so one
    // run of them reads exactly as the members read one at a time
    std::map<std::vector<std::size_t>,
             std::vector<sourcemeta::core::JSON::String>>
        groups;
    for (const auto &name : this->universe_) {
      std::vector<std::size_t> answering;
      const auto by_pattern{this->pattern_answers_.find(name)};
      for (std::size_t index = 0; index < this->witnesses_.size(); index += 1) {
        const auto &coverage{this->witnesses_.at(index).coverage};
        if (coverage.every || coverage.names.contains(name) ||
            (by_pattern != this->pattern_answers_.cend() &&
             std::ranges::contains(by_pattern->second, index))) {
          answering.push_back(index);
        }
      }

      groups[answering].push_back(name);
    }

    // A member that satisfies the subschema asks nothing further, which is
    // why it leads every disjunction: the keyword annotated such a member
    // wherever it applied, so naming it here states what the keyword stated
    auto assertions{sourcemeta::core::JSON::make_array()};
    for (const auto &group : groups) {
      auto disjunction{sourcemeta::core::JSON::make_array()};
      auto satisfied{sourcemeta::core::JSON::make_object()};
      auto named{sourcemeta::core::JSON::make_object()};
      for (const auto &name : group.second) {
        named.assign(name, subschema);
      }

      satisfied.assign("properties", std::move(named));
      disjunction.push_back(std::move(satisfied));

      for (const auto index : group.first) {
        disjunction.push_back(copy_of(this->witnesses_.at(index)));
      }

      auto assertion{sourcemeta::core::JSON::make_object()};
      assertion.assign("anyOf", std::move(disjunction));
      assertions.push_back(std::move(assertion));
    }

    // Nothing else speaks about the members a pattern that stands alone
    // reaches, so what the keyword asks of them is one question: either a
    // branch that covers them holds, or every one of them answers to the
    // subschema. It is asked of the instance the branches are read against,
    // which is the one holding the members rather than any member of it
    for (const auto &entry : this->independent_patterns_) {
      auto reached{sourcemeta::core::JSON::make_object()};
      reached.assign(entry.first, subschema);
      auto onto{sourcemeta::core::JSON::make_object()};
      onto.assign("patternProperties", std::move(reached));

      auto choice{sourcemeta::core::JSON::make_array()};
      choice.push_back(this->disjunction_of(entry.second));
      choice.push_back(std::move(onto));
      auto assertion{sourcemeta::core::JSON::make_object()};
      assertion.assign("anyOf", std::move(choice));
      assertions.push_back(std::move(assertion));
    }

    auto member{this->obligation_of(subschema, assertions, {})};

    // Whether the members no name reaches answer to the subschema is what a
    // pattern decides, and several patterns may be decided by several
    // branches, so each selection of them is read on its own and the readings
    // stand side by side. A selection that names fewer branches asks more of
    // the members, so the one the instance settles on is the one that holds,
    // and offering them all is offering exactly the question
    if (!this->pattern_groups_.empty()) {
      auto choice{sourcemeta::core::JSON::make_array()};

      // One reading per selection, counted down from the one that names every
      // group to the one that names none. The count is kept as a digit per
      // group rather than as a number, since the number of readings outgrows
      // what any number here could hold long before the groups run out
      std::vector<bool> selection(this->pattern_groups_.size(), true);
      while (true) {
        std::set<sourcemeta::core::JSON::String> padding;
        auto carriers{sourcemeta::core::JSON::make_array()};
        std::size_t position{0};
        for (const auto &group : this->pattern_groups_) {
          if (selection[position]) {
            padding.insert(group.second.cbegin(), group.second.cend());
            carriers.push_back(this->disjunction_of(group.first));
          }

          position += 1;
        }

        auto obligation{this->obligation_of(subschema, assertions, padding)};
        if (carriers.empty()) {
          choice.push_back(std::move(obligation));
        } else {
          carriers.push_back(std::move(obligation));
          auto guarded{sourcemeta::core::JSON::make_object()};
          guarded.assign("allOf", std::move(carriers));
          choice.push_back(std::move(guarded));
        }

        // Count the selection down by one: every group that already names
        // nothing goes back to naming something, and the first one that names
        // something stops. Finding none to stop at means the selection that
        // names nothing has just been read, which is the last of them
        std::size_t digit{0};
        while (digit < selection.size() && !selection[digit]) {
          selection[digit] = true;
          digit += 1;
        }

        if (digit == selection.size()) {
          break;
        }

        selection[digit] = false;
      }

      member = sourcemeta::core::JSON::make_object();
      member.assign("anyOf", std::move(choice));
    }

    // A branch that covers every member leaves nothing for the keyword to say
    // wherever it holds, and no run of members can spell that, so it answers
    // for the whole question at once instead
    auto unconditional{sourcemeta::core::JSON::make_array()};
    for (const auto &witness : this->witnesses_) {
      if (witness.coverage.every) {
        unconditional.push_back(copy_of(witness));
      }
    }

    if (!unconditional.empty()) {
      unconditional.push_back(std::move(member));
      member = sourcemeta::core::JSON::make_object();
      member.assign("anyOf", std::move(unconditional));
    }

    auto conjunction{schema.defines("allOf") && schema.at("allOf").is_array()
                         ? schema.at("allOf")
                         : sourcemeta::core::JSON::make_array()};
    conjunction.push_back(std::move(member));
    schema.assign("allOf", std::move(conjunction));
    schema.erase("unevaluatedProperties");
  }

  // What the keyword asks of this schema object alone. What sits outside the
  // branches covers its members whichever of them holds, and
  // `additionalProperties` reads only what stands beside it, so both that and
  // every member spoken for below are stated again here. Padding a pattern in
  // states the annotation for the members it reaches, and leaving it out hands
  // them to the subschema
  [[nodiscard]] auto
  obligation_of(const sourcemeta::core::JSON &subschema,
                const sourcemeta::core::JSON &assertions,
                const std::set<sourcemeta::core::JSON::String> &padded) const
      -> sourcemeta::core::JSON {
    auto obligation{sourcemeta::core::JSON::make_object()};
    auto padding{sourcemeta::core::JSON::make_object()};
    for (const auto &name : this->coverage_.names) {
      padding.assign(name, sourcemeta::core::JSON{true});
    }

    for (const auto &name : this->universe_) {
      padding.assign(name, sourcemeta::core::JSON{true});
    }

    if (!padding.empty()) {
      obligation.assign("properties", std::move(padding));
    }

    auto patterns{sourcemeta::core::JSON::make_object()};
    for (const auto &pattern : this->coverage_.patterns) {
      patterns.assign(pattern, sourcemeta::core::JSON{true});
    }

    for (const auto &pattern : padded) {
      patterns.assign(pattern, sourcemeta::core::JSON{true});
    }

    // A pattern that stands alone states the annotation for the members it
    // reaches here, and what those members owe is asked beside this, where the
    // branches that answer for them can be read against the same instance
    for (const auto &entry : this->independent_patterns_) {
      patterns.assign(entry.first, sourcemeta::core::JSON{true});
    }

    if (!patterns.empty()) {
      obligation.assign("patternProperties", std::move(patterns));
    }

    obligation.assign("additionalProperties", subschema);

    if (!assertions.empty()) {
      auto nested{sourcemeta::core::JSON::make_object()};
      nested.assign("allOf", assertions);
      auto conjunction{sourcemeta::core::JSON::make_array()};
      conjunction.push_back(std::move(nested));
      obligation.assign("allOf", std::move(conjunction));
    }

    return obligation;
  }

  // Whether a pattern reaches only members that nothing else speaks about. A
  // pattern another one can share a member with would have that member asked
  // for twice over, and both askings would have to be met, which asks more
  // than the keyword does. A name the keyword already knows carries a reading
  // of its own for the same reason
  [[nodiscard]] auto
  stands_alone(const sourcemeta::core::JSON::String &pattern,
               const std::vector<std::size_t> &carriers) const -> bool {
    for (const auto &group : this->pattern_groups_) {
      // Patterns answered for by the very same branches put the same question
      // to a member they share, so sharing one costs nothing
      if (group.first == carriers) {
        continue;
      }

      for (const auto &other : group.second) {
        if (!patterns_are_disjoint(pattern, other)) {
          return false;
        }
      }
    }

    for (const auto &local : this->coverage_.patterns) {
      if (!patterns_are_disjoint(pattern, local)) {
        return false;
      }
    }

    return !this->reaches_a_known_name(pattern);
  }

  // Whether a pattern leads any name the keyword is already reading member by
  // member. An expression that reaches no verdict is read as leading it
  [[nodiscard]] auto
  reaches_a_known_name(const sourcemeta::core::JSON::String &pattern) const
      -> bool {
    for (const auto *names : {&this->universe_, &this->coverage_.names}) {
      for (const auto &name : *names) {
        const auto matches{sourcemeta::core::matches_if_valid(pattern, name)};
        if (!matches.has_value() ||
            matches.value() != sourcemeta::core::RegexMatchResult::NoMatch) {
          return true;
        }
      }
    }

    return false;
  }

  // Any one of the given branches holding is what the question reads
  [[nodiscard]] auto
  disjunction_of(const std::vector<std::size_t> &indices) const
      -> sourcemeta::core::JSON {
    if (indices.size() == 1) {
      return copy_of(this->witnesses_.at(indices.front()));
    }

    auto disjunction{sourcemeta::core::JSON::make_array()};
    for (const auto index : indices) {
      disjunction.push_back(copy_of(this->witnesses_.at(index)));
    }

    auto wrapper{sourcemeta::core::JSON::make_object()};
    wrapper.assign("anyOf", std::move(disjunction));
    return wrapper;
  }

  // The schemas that decide a witness, spelled as one disjunct. A term read the
  // other way round is one decided by a condition failing
  [[nodiscard]] static auto copy_of(const CoverageWitness &witness)
      -> sourcemeta::core::JSON {
    auto conjunction{sourcemeta::core::JSON::make_array()};
    for (const auto &term : witness.terms) {
      if (!term.negated) {
        conjunction.push_back(term.schema);
        continue;
      }

      auto negation{sourcemeta::core::JSON::make_object()};
      negation.assign("not", term.schema);
      conjunction.push_back(std::move(negation));
    }

    if (conjunction.size() == 1) {
      return conjunction.at(0);
    }

    auto wrapper{sourcemeta::core::JSON::make_object()};
    wrapper.assign("allOf", std::move(conjunction));
    return wrapper;
  }

  mutable bool drops_{false};
  mutable PropertyCoverage coverage_;
  mutable std::set<sourcemeta::core::JSON::String> universe_;
  mutable std::vector<CoverageWitness> witnesses_;
  mutable std::vector<sourcemeta::core::JSON::String> properties_;
  mutable std::vector<sourcemeta::core::JSON::String> patterns_;
  mutable std::map<std::vector<std::size_t>,
                   std::set<sourcemeta::core::JSON::String>>
      pattern_groups_;
  mutable std::map<sourcemeta::core::JSON::String, std::vector<std::size_t>>
      pattern_answers_;
  mutable std::map<sourcemeta::core::JSON::String, std::vector<std::size_t>>
      independent_patterns_;
};
