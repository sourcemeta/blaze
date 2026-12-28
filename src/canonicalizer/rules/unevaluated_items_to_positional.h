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
        vocabularies.contains(
            SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR));

    // What points back at a schema holding this one would be rewritten into a
    // copy of that holder, which states the keyword again a level further down
    ONLY_CONTINUE_IF(
        !references_an_ancestor(frame, walker, vocabularies, location.pointer));

    // Everything the keyword is able to read names a leading run of indexes, so
    // one length says what it sees, except where branches decide that length
    // between them
    std::vector<sourcemeta::core::Pointer> branching;
    const auto bounds{item_reach_of(
        root, frame, walker, resolver, location, false, {}, &branching,
        sourcemeta::core::to_pointer(location.pointer))};
    ONLY_CONTINUE_IF(bounds.has_value() &&
                     item_reach_is_determinate(bounds.value()));
    this->reach_ = bounds.value().lower;
    this->destination_.clear();
    this->witnesses_.clear();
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

    if (!branching.empty()) {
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

      ONLY_CONTINUE_IF(collect_reach_witnesses(root, frame, walker, resolver,
                                               branching, {}, location.base, {},
                                               this->witnesses_, this->reach_));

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

      // Branches that reach the same index tell no run apart, so there is
      // nothing to ask index by index and what they reach has already widened
      // the run. What is left is the plain rename onto the run's end
      if (!this->witnesses_.empty()) {
        return true;
      }
    }

    // Nothing evaluates any index, so the keyword speaks for the whole array,
    // which is what a schema in `items` says. Otherwise it speaks for every
    // index past the run that is evaluated, which is what `additionalItems`
    // says
    this->destination_ = this->reach_.prefix == 0 ? "items" : "additionalItems";

    // Renaming onto a keyword already stated here would take its subschema
    // away, and the dialect only leaves that subschema aside while no tuple
    // sits beside it, which the padding is about to put there. The rule that
    // drops such a keyword outright gets there first unless something names it
    ONLY_CONTINUE_IF(!schema.defines(this->destination_));
    return true;
  }

  auto transform(sourcemeta::core::JSON &schema) const -> void override {
    if (!this->witnesses_.empty()) {
      this->ask_index_by_index(schema);
      return;
    }

    if (this->destination_.empty()) {
      schema.erase("unevaluatedItems");
      return;
    }

    if (this->reach_.prefix == 0) {
      schema.rename("unevaluatedItems", "items");
      return;
    }

    // `additionalItems` says nothing without a tuple beside it, and what it
    // says starts where that tuple ends, so the tuple has to run exactly as far
    // as everything else evaluates. Padding with `true` adds no constraint and
    // states the annotation that the run was evaluated, which is what the
    // applicators this stands in for already stated
    auto items{schema.defines("items") && schema.at("items").is_array()
                   ? schema.at("items")
                   : sourcemeta::core::JSON::make_array()};
    pad_to(items, this->reach_.prefix);
    schema.assign("items", std::move(items));
    schema.rename("unevaluatedItems", "additionalItems");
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

    return target.rebase(
        current.concat("unevaluatedItems"),
        current.concat(sourcemeta::core::JSON::String{this->destination_}));
  }

private:
  // How far the run of evaluated indexes goes is a question about one position
  // at a time, and a position is evaluated when any of the branches that reach
  // past it holds. That is a disjunction, so each position takes one `anyOf` of
  // its own and the branches stay where they are, which is what keeps this from
  // growing with the product of the sets of branches rather than their sum
  auto ask_index_by_index(sourcemeta::core::JSON &schema) const -> void {
    const auto subschema{schema.at("unevaluatedItems")};
    auto obligation{sourcemeta::core::JSON::make_object()};

    // What sits outside the branches reaches its run whichever of them holds,
    // and `additionalItems` reads only the tuple beside it, so the tuple runs
    // as far as anything spoken for below. Where nothing below reaches any
    // index there is no tuple to run past, and a schema in `items` is what
    // speaks for the whole array instead
    if (this->limit_ == 0) {
      obligation.assign("items", subschema);
    } else {
      auto tuple{sourcemeta::core::JSON::make_array()};
      pad_to(tuple, this->limit_);
      obligation.assign("items", std::move(tuple));
      obligation.assign("additionalItems", subschema);
    }

    // An index that satisfies the subschema asks nothing further, which is why
    // it leads every disjunction: the keyword annotated such an index wherever
    // it applied, so naming it here states what the keyword stated. Indexes
    // that the same schemas answer for are asked about together, since the
    // disjunction they share holds for all of them at once or for none
    auto assertions{sourcemeta::core::JSON::make_array()};
    auto index{this->reach_.prefix};
    while (index < this->limit_) {
      const auto answering{this->answering_at(index)};
      auto last{index};
      while (last + 1 < this->limit_ &&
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
      satisfied.assign("items", std::move(positional));
      disjunction.push_back(std::move(satisfied));

      for (const auto witness : answering) {
        disjunction.push_back(copy_of(this->witnesses_.at(witness)));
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
        unconditional.push_back(copy_of(witness));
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

  // The schemas that decide a witness, spelled as one disjunct. A term read the
  // other way round is one decided by a condition failing
  [[nodiscard]] static auto copy_of(const ReachWitness &witness)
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

  mutable ItemReach reach_;
  mutable std::size_t limit_{0};
  mutable sourcemeta::core::JSON::String destination_;
  mutable std::vector<ReachWitness> witnesses_;
};
