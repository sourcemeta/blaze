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

    // Everything the keyword is able to read names a leading run of indexes, so
    // one length says what it sees, except where branches decide that length
    // between them
    std::vector<sourcemeta::core::Pointer> branching;
    const auto bounds{item_reach_of(root, frame, walker, resolver, location,
                                    false, {}, &branching)};
    ONLY_CONTINUE_IF(bounds.has_value() &&
                     item_reach_is_determinate(bounds.value()));
    this->reach_ = bounds.value().lower;
    this->branching_ = sourcemeta::core::Pointer{};
    this->destination_.clear();
    this->copies_branches_ = false;

    const sourcemeta::core::JSON::String keyword{"unevaluatedItems"};
    if (unevaluated_items_is_unreachable(schema, this->reach_)) {
      // Taking the keyword away takes its subschema with it, so anything that
      // reaches inside would be left naming a place that is gone
      ONLY_CONTINUE_IF(!frame.has_references_through(
          location.pointer,
          sourcemeta::core::WeakPointer::Token{std::cref(keyword)}));
      return true;
    }

    if (!branching.empty()) {
      // Each set of branches has to answer for what the others evaluate, and
      // from inside one the others are out of sight, so every set but the first
      // is copied into the branches of that first one. Doing so leaves one set
      // fewer behind, and what is left is reached again on the next pass. Only
      // a set that sits on this very schema can be handled this way
      const auto here{sourcemeta::core::to_pointer(location.pointer)};

      // The front set is the one whose branches move rather than get copied,
      // and a `oneOf` is copied wherever it sits, so anything else goes first
      for (auto &candidate : branching) {
        if (!names_counted_branches(candidate)) {
          std::swap(branching.front(), candidate);
          break;
        }
      }

      // Moving a branch keeps the one name it had, where copying it would name
      // the same place twice, so a set that declares one goes to the front
      for (auto &candidate : branching) {
        if (!names_counted_branches(candidate) &&
            declares_identifier_within(frame, sourcemeta::core::to_weak_pointer(
                                                  here.concat(candidate)))) {
          std::swap(branching.front(), candidate);
          break;
        }
      }

      this->companions_.clear();
      for (auto index = branching.size(); index > 1; index -= 1) {
        const auto &candidate{branching.at(index - 1)};
        ONLY_CONTINUE_IF(!candidate.empty() &&
                         candidate.at(candidate.size() - 1).is_property());
        this->companions_.push_back(candidate);
      }

      // The keyword goes away from here, so nothing may be naming what it
      // holds. Each branch only moves a level down, and whatever names one is
      // pointed at where that branch went
      ONLY_CONTINUE_IF(!frame.has_references_through(
          location.pointer,
          sourcemeta::core::WeakPointer::Token{std::cref(keyword)}));

      // What the keyword holds is copied into every branch, so a name it
      // declares would name the same place as many times over
      const auto keyword_pointer{sourcemeta::core::to_weak_pointer(
          here.concat(sourcemeta::core::Pointer{"unevaluatedItems"}))};
      ONLY_CONTINUE_IF(!declares_identifier_within(frame, keyword_pointer));

      this->branching_ = branching.front();
      this->copies_branches_ = names_counted_branches(this->branching_);
      this->conditional_ = schema_states_conditional(schema, this->branching_);

      // The branches move inside wrappers unless they are copied in place, so
      // what the keyword names among them would come to mean the wrapper
      if (!this->conditional_ && !this->copies_branches_) {
        ONLY_CONTINUE_IF(!names_into(
            frame, keyword_pointer,
            sourcemeta::core::to_weak_pointer(here.concat(this->branching_))));
      }

      // Branches that are copied cannot carry a name, since the copy would
      // name the same place a second time
      // Branches that are copied stay where they are as well, so each copy can
      // go without the names the branch declares: the branch itself keeps them
      if (this->copies_branches_) {
        const auto branches{
            sourcemeta::core::to_weak_pointer(here.concat(this->branching_))};
        ONLY_CONTINUE_IF(!declares_resource_within(frame, branches));
        this->branch_names_ = names_within(frame, branches);
      }

      // Every other set of branches is copied into this one, so none of them
      // may declare a name that would then be declared twice, and none of them
      // may name a branch of the set that moves: the copies keep the pointer
      // they were written with, and what it named is a wrapper by then, the
      // very wrapper the copy sits in
      const auto moving{
          sourcemeta::core::to_weak_pointer(here.concat(this->branching_))};
      this->companion_names_.clear();
      this->companion_moved_.clear();
      for (const auto &companion : this->companions_) {
        const auto companion_pointer{
            sourcemeta::core::to_weak_pointer(here.concat(companion))};
        ONLY_CONTINUE_IF(!declares_resource_within(frame, companion_pointer));
        ONLY_CONTINUE_IF(
            collect_moved(frame, companion_pointer, moving,
                          sourcemeta::core::Pointer{
                              companion.at(companion.size() - 1).to_property()},
                          this->companion_moved_));
        // A carrier holds the one keyword the companion sits under, so a name
        // inside it reads from that keyword rather than from the whole path
        const sourcemeta::core::Pointer carried{
            companion.at(companion.size() - 1).to_property()};
        for (const auto &name : names_within(frame, companion_pointer)) {
          this->companion_names_.push_back(carried.concat(name));
        }

        // A companion `if` is copied together with the two cases it chooses
        // between, so neither of those may declare a name or name a branch
        if (companion.at(companion.size() - 1).to_property() == "if") {
          for (const auto &name : {"then", "else"}) {
            const auto case_relative{sourcemeta::core::Pointer{name}};
            const auto case_pointer{sourcemeta::core::to_weak_pointer(
                here.concat(companion.initial()).concat(case_relative))};
            ONLY_CONTINUE_IF(!declares_resource_within(frame, case_pointer));
            ONLY_CONTINUE_IF(collect_moved(frame, case_pointer, moving,
                                           case_relative,
                                           this->companion_moved_));
            for (const auto &anchor : names_within(frame, case_pointer)) {
              this->companion_names_.push_back(case_relative.concat(anchor));
            }
          }
        }
      }

      if (!this->conditional_) {
        return true;
      }

      // A successful `if` states its own annotations and they sit beside the
      // keyword, while from inside `then` they do not. Saying how far they run
      // is enough whenever that is one length, and asserting the condition a
      // second time is only needed when branches inside it decide the length
      const auto chooser_pointer{here.concat(this->branching_)};
      const auto chooser{
          frame.traverse(sourcemeta::core::to_weak_pointer(chooser_pointer))};
      ONLY_CONTINUE_IF(chooser.has_value());
      const auto chooser_reach{item_reach_of(root, frame, walker, resolver,
                                             chooser.value().get(), true, {})};
      this->copies_condition_ =
          !chooser_reach.has_value() ||
          !item_reach_is_determinate(chooser_reach.value());

      // The condition is copied into the case it chooses, and stays where it
      // is besides, so the copy can go without the names it declares
      if (this->copies_condition_) {
        const auto chooser_region{
            sourcemeta::core::to_weak_pointer(chooser_pointer)};
        ONLY_CONTINUE_IF(!declares_resource_within(frame, chooser_region));
        this->condition_names_ = names_within(frame, chooser_region);
        this->then_reach_ = this->reach_;
        return true;
      }

      // Both cases move inside a wrapper, so what the keyword names there
      // would come to mean the wrapper instead of the case
      for (const auto &name : {"then", "else"}) {
        ONLY_CONTINUE_IF(!names_into(
            frame, keyword_pointer,
            sourcemeta::core::to_weak_pointer(chooser_pointer.initial().concat(
                sourcemeta::core::Pointer{name}))));
      }

      this->then_reach_ =
          wider_item_reach(this->reach_, chooser_reach.value().lower);
      return true;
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
    if (!this->branching_.empty()) {
      if (this->conditional_) {
        this->push_into_conditionals(schema);
      } else {
        this->push_into_branches(schema);
      }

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
    if (!this->destination_.empty()) {
      return target.rebase(
          current.concat("unevaluatedItems"),
          current.concat(sourcemeta::core::JSON::String{this->destination_}));
    }

    // Branches that were copied rather than moved are still where they were,
    // and a name for one of them still means what it meant
    if (this->branching_.empty() || this->copies_branches_) {
      return std::nullopt;
    }

    // Each case gained a wrapper around it, so a name for the case itself now
    // names the wrapper, which asks for the keyword too. What the case said
    // sits one level further in, and that is what such a name meant
    if (this->conditional_) {
      const auto node{current.concat(this->branching_.initial())};
      for (const auto &name : {"then", "else"}) {
        const auto wrapped{node.concat(sourcemeta::core::Pointer{name})};
        if (target.starts_with(wrapped)) {
          return wrapped.concat(sourcemeta::core::Pointer{"allOf", 0})
              .concat(target.slice(wrapped.size()));
        }
      }

      return std::nullopt;
    }

    // Each branch gained a wrapper around it, so a name for the branch itself
    // now names the wrapper, and what the branch said sits one level further in

    const auto branches{current.concat(this->branching_)};
    if (!target.starts_with(branches) || target.size() <= branches.size() ||
        !target.at(branches.size()).is_index()) {
      return std::nullopt;
    }

    return branches.concat(target.at(branches.size()).to_index())
        .concat(sourcemeta::core::Pointer{"allOf", 0})
        .concat(target.slice(branches.size() + 1));
  }

private:
  // Whichever branch holds decides how far the reach goes, and the largest of
  // them is the reach, so the branch that states it is itself the witness that
  // the reach got that far. Each branch therefore answers for its own run,
  // which is what the keyword sitting inside it says. A branch that holds while
  // a wider one does too states a run that is shorter than the real one, and a
  // shorter run asks more of the instance rather than less, so the branch that
  // states the widest run is the one that carries the instance
  auto push_into_branches(sourcemeta::core::JSON &schema) const -> void {
    const auto subschema{schema.at("unevaluatedItems")};
    auto branches{sourcemeta::core::JSON::make_array()};

    const auto &set{sourcemeta::core::get(schema, this->branching_)};
    for (std::size_t index = 0; index < set.size(); index += 1) {
      auto wrapper{wrap(set.at(index), this->reach_, subschema)};
      if (this->copies_branches_) {
        erase_names(wrapper.at("allOf").at(0),
                    names_of_branch(this->branch_names_, index));
      }

      for (const auto &companion : this->companions_) {
        const auto &carried{companion.at(companion.size() - 1).to_property()};
        auto carrier{carrier_for(schema, companion)};
        erase_names(carrier, names_of_carrier(this->companion_names_, carried));
        respell(carrier, this->companion_moved_, carried);
        wrapper.at("allOf").push_back(std::move(carrier));
      }

      branches.push_back(std::move(wrapper));
    }

    // Exactly one of these branches holds, and asking each of them to answer
    // for the keyword as well would change how many do. So the branches stay
    // as they are, keeping that count, and a copy of them answers for the
    // keyword beside them. Only the branch that holds can answer there, which
    // makes the copy ask exactly what the keyword asked where it stood
    if (this->copies_branches_) {
      auto carrier{sourcemeta::core::JSON::make_object()};
      carrier.assign("anyOf", std::move(branches));
      auto conjunction{schema.defines("allOf") && schema.at("allOf").is_array()
                           ? schema.at("allOf")
                           : sourcemeta::core::JSON::make_array()};
      conjunction.push_back(std::move(carrier));
      schema.assign("allOf", std::move(conjunction));
      schema.erase("unevaluatedItems");
      return;
    }

    sourcemeta::core::get(schema, this->branching_) = std::move(branches);
    schema.erase("unevaluatedItems");
  }

  // A failed `if` suppresses `then` outright and states nothing, so the two
  // cases answer for different runs and each is given its own
  auto push_into_conditionals(sourcemeta::core::JSON &schema) const -> void {
    const auto subschema{schema.at("unevaluatedItems")};
    auto &node{sourcemeta::core::get(schema, this->branching_.initial())};
    // An `if` with nothing to choose between still states its annotations when
    // it holds and none when it fails, which is the same as choosing between
    // two schemas that ask nothing of the instance
    const auto *stated_consequent{node.try_at("then")};
    const auto *stated_alternative{node.try_at("else")};
    const auto consequent{stated_consequent == nullptr
                              ? sourcemeta::core::JSON{true}
                              : *stated_consequent};
    const auto alternative{stated_alternative == nullptr
                               ? sourcemeta::core::JSON{true}
                               : *stated_alternative};
    // A successful `if` states its own annotations and they sit beside the
    // keyword, while from inside `then` they do not, so the condition is
    // asserted again there. It held already wherever `then` applied, so asking
    // for it changes no verdict, and what it evaluates comes into view
    auto consequent_wrapper{wrap(consequent, this->then_reach_, subschema)};
    if (this->copies_condition_) {
      auto condition{node.at("if")};
      erase_names(condition, this->condition_names_);
      consequent_wrapper.at("allOf").push_back(std::move(condition));
    }

    auto alternative_wrapper{wrap(alternative, this->reach_, subschema)};

    // Neither case can see the other sets of branches from where it sits, and
    // both have to answer for what those evaluate, so each takes a copy
    for (const auto &companion : this->companions_) {
      const auto &carried{companion.at(companion.size() - 1).to_property()};
      auto carrier{carrier_for(schema, companion)};
      erase_names(carrier, names_of_carrier(this->companion_names_, carried));
      respell(carrier, this->companion_moved_, carried);
      consequent_wrapper.at("allOf").push_back(carrier);
      alternative_wrapper.at("allOf").push_back(std::move(carrier));
    }

    node.assign("then", std::move(consequent_wrapper));
    node.assign("else", std::move(alternative_wrapper));
    schema.erase("unevaluatedItems");
  }

  // Wrapping rather than merging keeps a branch that states the same keyword,
  // or that is spelled as a boolean, from colliding with what goes beside it.
  // An `allOf` is an in-place applicator, so what the branch evaluates is still
  // adjacent to the keyword
  // Every reference a copy states into the set of branches that moves, told
  // where that branch went. Answers no when it meets one it cannot respell, in
  // which case the copy cannot be made at all
  [[nodiscard]] static auto
  collect_moved(const sourcemeta::core::SchemaFrame &frame,
                const sourcemeta::core::WeakPointer &from,
                const sourcemeta::core::WeakPointer &region,
                const sourcemeta::core::Pointer &prefix,
                std::vector<MovedReference> &into) -> bool {
    bool answered{true};
    frame.for_each_reference_from(
        from,
        [&](const sourcemeta::core::SchemaReferenceType,
            const sourcemeta::core::WeakPointer &origin,
            const sourcemeta::core::SchemaFrame::Reference &reference) -> void {
          const auto destination{frame.traverse(reference.destination)};
          if (!destination.has_value() ||
              !destination.value().get().pointer.starts_with(region)) {
            return;
          }

          const auto spelling{moved_reference(frame, region, reference)};
          if (!spelling.has_value()) {
            answered = false;
            return;
          }

          into.push_back({.origin = prefix.concat(sourcemeta::core::to_pointer(
                              origin.resolve_from(from))),
                          .spelling = spelling.value()});
        });

    return answered;
  }

  // Reads those spellings into a copy, each at the place the reference sits
  static auto respell(sourcemeta::core::JSON &copy,
                      const std::vector<MovedReference> &moved,
                      const sourcemeta::core::JSON::String &keyword) -> void {
    for (const auto &entry : moved) {
      if (entry.origin.empty() || !entry.origin.at(0).is_property()) {
        continue;
      }

      const auto &head{entry.origin.at(0).to_property()};
      if (head != keyword &&
          !(keyword == "if" && (head == "then" || head == "else"))) {
        continue;
      }

      sourcemeta::core::get(copy, entry.origin.initial())
          .assign("$ref", sourcemeta::core::JSON{entry.spelling});
    }
  }

  // The names one branch declares, read from that branch rather than from the
  // set it sits in
  [[nodiscard]] static auto
  names_of_branch(const std::vector<sourcemeta::core::Pointer> &names,
                  const std::size_t index)
      -> std::vector<sourcemeta::core::Pointer> {
    std::vector<sourcemeta::core::Pointer> result;
    for (const auto &name : names) {
      if (!name.empty() && name.at(0).is_index() &&
          name.at(0).to_index() == index) {
        result.push_back(name.slice(1));
      }
    }

    return result;
  }

  // The names a carrier holds. A carrier takes one keyword, and the two cases
  // an `if` chooses between go with it, so those read from it as well
  [[nodiscard]] static auto
  names_of_carrier(const std::vector<sourcemeta::core::Pointer> &names,
                   const sourcemeta::core::JSON::String &keyword)
      -> std::vector<sourcemeta::core::Pointer> {
    std::vector<sourcemeta::core::Pointer> result;
    for (const auto &name : names) {
      if (name.empty() || !name.at(0).is_property()) {
        continue;
      }

      const auto &head{name.at(0).to_property()};
      if (head == keyword ||
          (keyword == "if" && (head == "then" || head == "else"))) {
        result.push_back(name);
      }
    }

    return result;
  }

  [[nodiscard]] static auto wrap(const sourcemeta::core::JSON &branch,
                                 const ItemReach reach,
                                 const sourcemeta::core::JSON &subschema)
      -> sourcemeta::core::JSON {
    auto wrapper{sourcemeta::core::JSON::make_object()};
    auto nested{sourcemeta::core::JSON::make_array()};
    nested.push_back(branch);
    wrapper.assign("allOf", std::move(nested));

    // What sits outside a branch evaluates its run whichever branch holds, and
    // from inside the branch that run is out of sight, so it is stated again
    // here. A `true` in a tuple asks nothing of the index it covers and states
    // that the index was evaluated, which was already true of it
    if (reach.every) {
      wrapper.assign("items", sourcemeta::core::JSON{true});
    } else if (reach.prefix > 0) {
      auto padding{sourcemeta::core::JSON::make_array()};
      pad_to(padding, reach.prefix);
      wrapper.assign("items", std::move(padding));
    }

    wrapper.assign("unevaluatedItems", subschema);
    return wrapper;
  }

  // The other sets of branches are copied in rather than moved, which asks the
  // instance for what it was asked for already and so changes no verdict, while
  // putting what they evaluate where the keyword can read it. Only the keyword
  // that branches is carried, never the schema around it, so a set that sits
  // beside this one cannot drag this one along with it
  [[nodiscard]] static auto carrier_for(const sourcemeta::core::JSON &schema,
                                        const sourcemeta::core::Pointer &path)
      -> sourcemeta::core::JSON {
    const auto &holder{path.size() == 1
                           ? schema
                           : sourcemeta::core::get(schema, path.initial())};
    const auto &keyword{path.at(path.size() - 1).to_property()};
    auto carrier{sourcemeta::core::JSON::make_object()};
    carrier.assign(keyword, holder.at(keyword));

    if (keyword == "if") {
      if (holder.defines("then")) {
        carrier.assign("then", holder.at("then"));
      }

      if (holder.defines("else")) {
        carrier.assign("else", holder.at("else"));
      }
    }

    return carrier;
  }

  [[nodiscard]] static auto
  schema_states_conditional(const sourcemeta::core::JSON &schema,
                            const sourcemeta::core::Pointer &path) -> bool {
    const auto &node{sourcemeta::core::get(schema, path.initial())};
    return node.is_object() && node.defines("if") &&
           &node.at("if") == &sourcemeta::core::get(schema, path);
  }

  // Whether a set of branches counts how many of them hold, which copying them
  // preserves and asking more of them does not
  [[nodiscard]] static auto
  names_counted_branches(const sourcemeta::core::Pointer &path) -> bool {
    return !path.empty() && path.at(path.size() - 1).is_property() &&
           path.at(path.size() - 1).to_property() == "oneOf";
  }

  static auto pad_to(sourcemeta::core::JSON &items, const std::size_t length)
      -> void {
    while (items.size() < length) {
      items.push_back(sourcemeta::core::JSON{true});
    }
  }

  // Whether the keyword cannot constrain any index of any instance the schema
  // accepts, which makes taking it away the whole of the rewrite
  [[nodiscard]] static auto
  unevaluated_items_is_unreachable(const sourcemeta::core::JSON &schema,
                                   const ItemReach reach) -> bool {
    if (!type_admits_array(schema) || reach.every) {
      return true;
    }

    const auto *max_items{schema.try_at("maxItems")};
    if (max_items == nullptr || !max_items->is_integer()) {
      return false;
    }

    const auto bound{max_items->to_integer()};
    return bound >= 0 && std::cmp_less_equal(bound, reach.prefix);
  }

  [[nodiscard]] static auto
  type_admits_array(const sourcemeta::core::JSON &schema) -> bool {
    const auto *type{schema.try_at("type")};
    if (type == nullptr) {
      return true;
    }

    if (type->is_string()) {
      return type->to_string() == "array";
    }

    if (!type->is_array()) {
      return true;
    }

    for (const auto &entry : type->as_array()) {
      if (entry.is_string() && entry.to_string() == "array") {
        return true;
      }
    }

    return false;
  }

  mutable ItemReach reach_;
  mutable ItemReach then_reach_;
  mutable bool copies_condition_{false};
  mutable bool conditional_{false};
  mutable bool copies_branches_{false};
  mutable sourcemeta::core::JSON::String destination_;
  mutable sourcemeta::core::Pointer branching_;
  mutable std::vector<sourcemeta::core::Pointer> companions_;
  mutable std::vector<sourcemeta::core::Pointer> branch_names_;
  mutable std::vector<sourcemeta::core::Pointer> companion_names_;
  mutable std::vector<sourcemeta::core::Pointer> condition_names_;
  mutable std::vector<MovedReference> companion_moved_;
};
