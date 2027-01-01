class UnevaluatedItemsToPositional final : public SchemaTransformRule {
public:
  using reframe_after_transform = std::true_type;

  UnevaluatedItemsToPositional()
      : SchemaTransformRule{"unevaluated_items_to_positional"} {
  }

  [[nodiscard]] auto condition(
      const sourcemeta::core::JSON &schema, const sourcemeta::core::JSON &root,
      const sourcemeta::core::SchemaVocabularies &vocabularies,
      const sourcemeta::core::SchemaFrame &frame,
      const sourcemeta::core::SchemaFrame::Location &location,
      const sourcemeta::core::SchemaWalker &walker,
      const sourcemeta::core::SchemaResolver &resolver) const -> bool override {
    ONLY_CONTINUE_IF(
        schema.is_object() && schema.defines("unevaluatedItems") &&
        (vocabularies.contains(
             SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR) ||
         (vocabularies.contains(
              SchemaVocabularies::Known::JSON_SCHEMA_2020_12_UNEVALUATED) &&
          vocabularies.contains(
              SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR))));
    this->spelling_ = item_spelling_of(vocabularies);

    // Everything the keyword is able to read names a leading run of indexes, so
    // one length says what it sees, except where branches decide that length
    // between them
    std::vector<sourcemeta::core::Pointer> branching;
    std::vector<sourcemeta::core::Pointer> matching;
    const auto bounds{item_reach_of(
        root, frame, walker, resolver, location, false, {}, &branching,
        sourcemeta::core::to_pointer(location.pointer), &matching)};
    ONLY_CONTINUE_IF(bounds.has_value() &&
                     item_reach_is_determinate(bounds.value()));
    this->reach_ = bounds.value().lower;
    this->destination_.clear();
    this->witnesses_.clear();
    this->matchers_.clear();
    this->index_by_index_ = false;
    this->limit_ = 0;

    const sourcemeta::core::JSON::String keyword{"unevaluatedItems"};
    if (unevaluated_items_is_unreachable(schema, walker, vocabularies,
                                         this->reach_)) {
      // Taking the keyword away takes its subschema with it, so anything that
      // reaches inside would be left naming a place that is gone
      ONLY_CONTINUE_IF(!frame.has_references_through(
          location.pointer,
          sourcemeta::core::WeakPointer::Token{std::cref(keyword)}));
      return true;
    }

    // A `contains` stated beside the keyword, or reached from there by a
    // reference or an `allOf`, applies wherever the keyword does and so states
    // no terms of its own
    std::vector<ReachMatcher> sites;
    sites.reserve(matching.size());
    for (const auto &site : matching) {
      sites.push_back(ReachMatcher{.terms = {}, .pointer = site});
    }

    if (!branching.empty()) {
      ONLY_CONTINUE_IF(collect_reach_witnesses(
          root, frame, walker, resolver, branching, {}, location, {},
          this->witnesses_, this->reach_, sites));

      // A run reaching every index has no last position to speak about, so it
      // answers for the whole question rather than index by index, and the rest
      // of the answer runs as far as the furthest run that ends somewhere
      this->limit_ = this->reach_.prefix;
      for (const auto &witness : this->witnesses_) {
        if (!witness.reach.every) {
          this->limit_ = std::max(this->limit_, witness.reach.prefix);
        }
      }

      // Branches that all reach every index leave the keyword nothing to
      // speak about whichever of them holds, so it goes the way an unreachable
      // one goes. What reaches inside it was turned down above
      if (this->reach_.every) {
        this->witnesses_.clear();
        return true;
      }
    }

    // Each `contains` is read as a term stands beside the keyword it is copied
    // next to, which is what says whether it may be copied at all
    for (auto &site : sites) {
      WitnessTerm term;
      ONLY_CONTINUE_IF(
          witness_term(root, frame, site.pointer, false, location, term));
      site.schema = std::move(term.schema);
      this->matchers_.push_back(std::move(site));
    }

    // A `contains` that only applies while a branch holds excuses an index only
    // then. Whether it applies is a question about the whole array and what it
    // excused is a question about one index, which no single subschema over
    // every index can hold, so such a keyword is spelled out position by
    // position however far the branches reach
    const auto conditional{std::ranges::any_of(
        this->matchers_, [](const ReachMatcher &matcher) -> bool {
          return !matcher.terms.empty();
        })};

    // Branches that reach the same index tell no run apart, so there is
    // nothing to ask index by index and what they reach has already widened
    // the run. What is left is the plain rename onto the run's end
    if (!this->witnesses_.empty() || conditional) {
      // The keyword goes away from here and comes back once for every index it
      // could have spoken about, so nothing may be naming what it holds, and
      // what it holds may not declare a name of its own
      ONLY_CONTINUE_IF(!frame.has_references_through(
          location.pointer,
          sourcemeta::core::WeakPointer::Token{std::cref(keyword)}));
      ONLY_CONTINUE_IF(!declares_identifier_within(
          frame, sourcemeta::core::to_weak_pointer(
                     sourcemeta::core::to_pointer(location.pointer)
                         .concat(sourcemeta::core::Pointer{keyword}))));
      this->index_by_index_ = true;
      return true;
    }

    // Nothing evaluates any index, so the keyword speaks for the whole array,
    // which is what a schema in `items` says in either dialect: before 2020-12
    // because that keyword holds both shapes, and from 2020-12 on because the
    // keyword for the rest stands alone where no positions sit before it.
    // Otherwise it speaks for every index past the run that is evaluated, which
    // is what the keyword for the rest says
    this->destination_ =
        this->reach_.prefix == 0 ? ITEMS_KEYWORD : this->spelling_.rest;

    // Renaming onto a keyword already stated here would take its subschema
    // away, and the dialect only leaves that subschema aside while no tuple
    // sits beside it, which the padding is about to put there. The rule that
    // drops such a keyword outright gets there first unless something names it
    ONLY_CONTINUE_IF(!schema.defines(this->destination_));
    return true;
  }

  auto transform(sourcemeta::core::JSON &schema) const -> void override {
    if (this->index_by_index_) {
      this->ask_index_by_index(schema);
      return;
    }

    if (this->destination_.empty()) {
      schema.erase("unevaluatedItems");
      return;
    }

    // What speaks for the rest says where it starts by where the positions end,
    // so those have to run exactly as far as everything else evaluates. Padding
    // with `true` adds no constraint and states the annotation that the run was
    // evaluated, which is what the applicators this stands in for already
    // stated. Before 2020-12 the keyword for the rest is ignored outright
    // without positions beside it, which is the other reason they are written
    if (this->reach_.prefix > 0) {
      auto positions{schema.defines(this->spelling_.positional) &&
                             schema.at(this->spelling_.positional).is_array()
                         ? schema.at(this->spelling_.positional)
                         : sourcemeta::core::JSON::make_array()};
      pad_to(positions, this->reach_.prefix);
      schema.assign(this->spelling_.positional, std::move(positions));
    }

    if (this->matchers_.empty()) {
      schema.rename("unevaluatedItems",
                    sourcemeta::core::JSON::String{this->destination_});
      return;
    }

    auto obligation{this->obligation_of(schema)};
    schema.erase("unevaluatedItems");
    schema.assign(sourcemeta::core::JSON::String{this->destination_},
                  std::move(obligation));
  }

  [[nodiscard]] auto rereference(const std::string_view,
                                 const sourcemeta::core::Pointer &,
                                 const sourcemeta::core::Pointer &target,
                                 const sourcemeta::core::Pointer &current) const
      -> std::optional<sourcemeta::core::Pointer> override {
    // Nothing moves when the question is asked index by index: the branches
    // stay where they stand and every copy is made beside them
    if (this->destination_.empty()) {
      return std::nullopt;
    }

    // Where a `contains` answers for an index as well, what the keyword said
    // becomes one choice among several, so it lands a level further down
    auto moved{
        current.concat(sourcemeta::core::JSON::String{this->destination_})};
    if (!this->matchers_.empty()) {
      moved = moved.concat(
          sourcemeta::core::Pointer{"anyOf", this->matchers_.size()});
    }

    return target.rebase(current.concat("unevaluatedItems"), moved);
  }

private:
  // How far the run of evaluated indexes goes is a question about one position
  // at a time, and a position is evaluated when any of the branches that reach
  // past it holds. That is a disjunction, so each position takes one `anyOf` of
  // its own and the branches stay where they are, which is what keeps this from
  // growing with the product of the sets of branches rather than their sum
  auto ask_index_by_index(sourcemeta::core::JSON &schema) const -> void {
    const auto subschema{this->obligation_of(schema)};
    const auto groups{this->conditional_matchers()};
    auto obligation{sourcemeta::core::JSON::make_object()};

    // What sits outside the branches reaches its run whichever of them holds,
    // and what speaks for the rest starts where the positions end, so those run
    // as far as anything spoken for below. Where nothing below reaches any
    // index there are no positions to run past, and a schema in `items` is what
    // speaks for the whole array instead
    if (groups.empty()) {
      if (this->limit_ == 0) {
        obligation.assign(ITEMS_KEYWORD, subschema);
      } else {
        auto positions{sourcemeta::core::JSON::make_array()};
        pad_to(positions, this->limit_);
        obligation.assign(this->spelling_.positional, std::move(positions));
        obligation.assign(this->spelling_.rest, subschema);
      }
    } else {
      obligation = this->tail_obligation(subschema, groups);
    }

    // An index that satisfies the subschema asks nothing further, which is why
    // it leads every disjunction: the keyword annotated such an index wherever
    // it applied, so naming it here states what the keyword stated. Indexes
    // that the same schemas answer for are asked about together, since the
    // disjunction they share holds for all of them at once or for none. What a
    // `contains` excused is a question about one index rather than about all of
    // them alike, so where one of those is in play no two indexes are asked
    // about together
    auto assertions{sourcemeta::core::JSON::make_array()};
    auto index{this->reach_.prefix};
    while (index < this->limit_) {
      const auto answering{this->answering_at(index)};
      auto last{index};
      while (groups.empty() && last + 1 < this->limit_ &&
             this->answering_at(last + 1) == answering) {
        last += 1;
      }

      auto disjunction{sourcemeta::core::JSON::make_array()};
      auto positional{sourcemeta::core::JSON::make_array()};
      pad_to(positional, index);
      while (positional.size() <= last) {
        positional.push_back(subschema);
      }

      auto satisfied{sourcemeta::core::JSON::make_object()};
      satisfied.assign(this->spelling_.positional, std::move(positional));
      disjunction.push_back(std::move(satisfied));

      for (const auto witness : answering) {
        disjunction.push_back(copy_of(this->witnesses_.at(witness).terms));
      }

      for (const auto &group : groups) {
        for (const auto &excuse : group.second) {
          auto matched{sourcemeta::core::JSON::make_array()};
          pad_to(matched, index);
          matched.push_back(excuse);
          auto position{sourcemeta::core::JSON::make_object()};
          position.assign(this->spelling_.positional, std::move(matched));
          auto conjunction{sourcemeta::core::JSON::make_array()};
          conjunction.push_back(group.first);
          conjunction.push_back(std::move(position));
          auto excused{sourcemeta::core::JSON::make_object()};
          excused.assign("allOf", std::move(conjunction));
          disjunction.push_back(std::move(excused));
        }
      }

      auto assertion{sourcemeta::core::JSON::make_object()};
      assertion.assign("anyOf", std::move(disjunction));
      assertions.push_back(std::move(assertion));
      index = last + 1;
    }

    if (!assertions.empty()) {
      auto nested{sourcemeta::core::JSON::make_object()};
      nested.assign("allOf", std::move(assertions));
      auto conjunction{sourcemeta::core::JSON::make_array()};
      conjunction.push_back(std::move(nested));
      obligation.assign("allOf", std::move(conjunction));
    }

    // A branch that reaches every index leaves nothing for the keyword to say
    // wherever it holds, and no run of indexes can spell that, so it answers
    // for the whole question at once instead
    auto unconditional{sourcemeta::core::JSON::make_array()};
    for (const auto &witness : this->witnesses_) {
      if (witness.reach.every) {
        unconditional.push_back(copy_of(witness.terms));
      }
    }

    auto member{std::move(obligation)};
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
    schema.erase("unevaluatedItems");
  }

  // What the keyword asks of an index it still speaks about. That is its own
  // subschema on its own, and a choice between that and whatever a `contains`
  // applying wherever the keyword does matched, since an index the latter
  // matched counts as evaluated and so was never one the keyword spoke about.
  // The choice reads the same for every index, which is what lets it stand in
  // for the subschema wherever that subschema is written below. A `contains`
  // that applies only sometimes reads differently from one index to the next
  // and is answered for apart from this
  [[nodiscard]] auto obligation_of(const sourcemeta::core::JSON &schema) const
      -> sourcemeta::core::JSON {
    auto choice{sourcemeta::core::JSON::make_array()};
    for (const auto &matcher : this->matchers_) {
      if (matcher.terms.empty()) {
        choice.push_back(matcher.schema);
      }
    }

    if (choice.empty()) {
      return schema.at("unevaluatedItems");
    }

    choice.push_back(schema.at("unevaluatedItems"));
    auto result{sourcemeta::core::JSON::make_object()};
    result.assign("anyOf", std::move(choice));
    return result;
  }

  // The `contains` keywords that only excuse an index while a branch holds,
  // gathered by the schemas that say so. Two of them under the same branch ask
  // the array one question rather than two
  [[nodiscard]] auto conditional_matchers() const -> std::vector<
      std::pair<sourcemeta::core::JSON, std::vector<sourcemeta::core::JSON>>> {
    std::vector<
        std::pair<sourcemeta::core::JSON, std::vector<sourcemeta::core::JSON>>>
        groups;
    for (const auto &matcher : this->matchers_) {
      if (matcher.terms.empty()) {
        continue;
      }

      auto guard{copy_of(matcher.terms)};
      const auto existing{
          std::ranges::find_if(groups, [&guard](const auto &group) -> bool {
            return group.first == guard;
          })};
      if (existing == groups.cend()) {
        groups.emplace_back(
            std::move(guard),
            std::vector<sourcemeta::core::JSON>{matcher.schema});
        continue;
      }

      existing->second.push_back(matcher.schema);
    }

    return groups;
  }

  // What the keyword asks of every index past the run, where a `contains`
  // excuses an index only while a branch holds. Whether it applies is a
  // question about the whole array and what it excused is a question about one
  // index, and a subschema speaking for every index alike can hold only the
  // second, so the array is asked which of them apply, one set of them at a
  // time. Each answer carries what that set leaves the keyword to say: the set
  // naming exactly the ones that do apply says the obligation itself, and every
  // smaller set says something stronger that implies it, so a choice between
  // them all asks neither more nor less than the keyword did
  [[nodiscard]] auto tail_obligation(
      const sourcemeta::core::JSON &subschema,
      const std::vector<std::pair<sourcemeta::core::JSON,
                                  std::vector<sourcemeta::core::JSON>>> &groups)
      const -> sourcemeta::core::JSON {
    auto choices{sourcemeta::core::JSON::make_array()};
    std::vector<bool> selection(groups.size(), false);
    auto remaining{true};
    while (remaining) {
      auto conjunction{sourcemeta::core::JSON::make_array()};
      auto choice{sourcemeta::core::JSON::make_array()};
      for (std::size_t group = 0; group < groups.size(); group += 1) {
        if (!selection.at(group)) {
          continue;
        }

        conjunction.push_back(groups.at(group).first);
        for (const auto &excuse : groups.at(group).second) {
          choice.push_back(excuse);
        }
      }

      auto rest{subschema};
      if (!choice.empty()) {
        choice.push_back(subschema);
        rest = sourcemeta::core::JSON::make_object();
        rest.assign("anyOf", std::move(choice));
      }

      auto region{sourcemeta::core::JSON::make_object()};
      if (this->limit_ == 0) {
        region.assign(ITEMS_KEYWORD, std::move(rest));
      } else {
        auto positions{sourcemeta::core::JSON::make_array()};
        pad_to(positions, this->limit_);
        region.assign(this->spelling_.positional, std::move(positions));
        region.assign(this->spelling_.rest, std::move(rest));
      }

      conjunction.push_back(std::move(region));
      auto answer{sourcemeta::core::JSON::make_object()};
      answer.assign("allOf", std::move(conjunction));
      choices.push_back(std::move(answer));
      remaining = advance(selection);
    }

    auto result{sourcemeta::core::JSON::make_object()};
    result.assign("anyOf", std::move(choices));
    return result;
  }

  // The next set after the given one, reading it as a count of which groups are
  // in. Counting the sets out of an integer instead would go wrong once there
  // are as many groups as that integer has bits, and go wrong quietly: the
  // count would start over, and a run naming fewer sets than there are states
  // something stronger than the keyword did
  static auto advance(std::vector<bool> &selection) -> bool {
    for (std::size_t group = 0; group < selection.size(); group += 1) {
      if (!selection.at(group)) {
        selection.at(group) = true;
        return true;
      }

      selection.at(group) = false;
    }

    return false;
  }

  // Which witnesses answer for the given index
  [[nodiscard]] auto answering_at(const std::size_t index) const
      -> std::vector<std::size_t> {
    std::vector<std::size_t> answering;
    for (std::size_t witness = 0; witness < this->witnesses_.size();
         witness += 1) {
      const auto reach{this->witnesses_.at(witness).reach};
      if (reach.every || reach.prefix > index) {
        answering.push_back(witness);
      }
    }

    return answering;
  }

  // The schemas that decide a witness or a matcher, spelled as one disjunct. A
  // term read the other way round is one decided by a condition failing
  [[nodiscard]] static auto copy_of(const std::vector<WitnessTerm> &terms)
      -> sourcemeta::core::JSON {
    auto conjunction{sourcemeta::core::JSON::make_array()};
    for (const auto &term : terms) {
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

  static auto pad_to(sourcemeta::core::JSON &items, const std::size_t length)
      -> void {
    while (items.size() < length) {
      items.push_back(sourcemeta::core::JSON{true});
    }
  }

  // Whether the keyword cannot constrain any index of any instance the schema
  // accepts, which makes taking it away the whole of the rewrite
  [[nodiscard]] static auto unevaluated_items_is_unreachable(
      const sourcemeta::core::JSON &schema,
      const sourcemeta::core::SchemaWalker &walker,
      const sourcemeta::core::SchemaVocabularies &vocabularies,
      const ItemReach reach) -> bool {
    if (!type_admits(schema, walker, vocabularies, "array") || reach.every) {
      return true;
    }

    const auto *max_items{schema.try_at("maxItems")};
    if (max_items == nullptr || !max_items->is_integer()) {
      return false;
    }

    const auto bound{max_items->to_integer()};
    return bound >= 0 && std::cmp_less_equal(bound, reach.prefix);
  }

  // NOLINTNEXTLINE(cert-err58-cpp,bugprone-throwing-static-initialization)
  static inline const sourcemeta::core::JSON::String ITEMS_KEYWORD{"items"};

  mutable ItemSpelling spelling_;
  mutable ItemReach reach_;
  mutable std::vector<ReachMatcher> matchers_;
  mutable bool index_by_index_{false};
  mutable std::size_t limit_{0};
  mutable sourcemeta::core::JSON::String destination_;
  mutable std::vector<ReachWitness> witnesses_;
};
