#ifndef SOURCEMETA_BLAZE_CANONICALIZER_HELPERS_H_
#define SOURCEMETA_BLAZE_CANONICALIZER_HELPERS_H_

// TODO: Move upstream
inline auto is_in_place_applicator(const SchemaKeywordType type) -> bool {
  return type == SchemaKeywordType::ApplicatorValueOrElementsInPlace ||
         type == SchemaKeywordType::ApplicatorMembersInPlaceSome ||
         type == SchemaKeywordType::ApplicatorElementsInPlace ||
         type == SchemaKeywordType::ApplicatorElementsInPlaceSome ||
         type == SchemaKeywordType::ApplicatorElementsInPlaceSomeNegate ||
         type == SchemaKeywordType::ApplicatorValueInPlaceMaybe ||
         type == SchemaKeywordType::ApplicatorValueInPlaceOther ||
         type == SchemaKeywordType::ApplicatorValueInPlaceNegate;
}

// TODO: Move upstream, so that this reads the base dialect through
// `ref_overrides_adjacent_keywords` rather than naming every vocabulary that
// answers to it here
// Up to Draft 7, a reference takes the place of every keyword that sits beside
// it, down to the dialect the document names where the two sit together at the
// top of a document. A hyper-schema of one of those drafts says the same of a
// reference as the draft it extends, and says it in a vocabulary of its own,
// so each one answers here for itself
inline auto reference_overrides_siblings(const SchemaVocabularies &vocabularies)
    -> bool {
  return vocabularies.contains_any(
      {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_7,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_7_HYPER,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_6,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_6_HYPER,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4_HYPER,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3_HYPER});
}

// TODO: Move upstream, so that the compiler can share this predicate rather
// than repeating the same check
// Draft 3 and Draft 4 read "integer" as a number written without a fractional
// part, so `3.0` is not one there, and `type: "integer"` says something that
// an `enum` of integral values cannot. Draft 6 onwards widened it to any
// number whose fractional part is zero. Kept in step with
// `integral_reals_are_integers` in the
// compiler, which decides the same question when evaluating, other than the
// OpenAPI 3.0 Schema Object that the compiler's copy also names. No rule here
// reaches that dialect, as every one of them asks for a JSON Schema
// vocabulary, so adding it would be a line no test could hold. A rule that
// does come to reach it needs it here too
inline auto integral_reals_are_integers(const SchemaVocabularies &vocabularies)
    -> bool {
  return !vocabularies.contains_any(
      {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3_HYPER,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4,
       SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4_HYPER});
}

// The types an instance can have and still equal this value. Equality reads a
// number by its value and not by its spelling, so every numeric spelling can
// equal an integral option, which is what keeps two branches that name the
// same number from reading as branches no instance can match at once
inline auto types_that_can_equal(const sourcemeta::core::JSON &value)
    -> sourcemeta::core::JSON::TypeSet {
  using Type = sourcemeta::core::JSON::Type;
  sourcemeta::core::JSON::TypeSet result;
  if (!value.is_number()) {
    result.set(std::to_underlying(value.type()));
    return result;
  }

  result.set(std::to_underlying(Type::Real));
  result.set(std::to_underlying(Type::Decimal));
  if (value.is_integral()) {
    result.set(std::to_underlying(Type::Integer));
  }

  return result;
}

// Whether an instance of a type the schema admits can equal this value.
// Equality reads a number by its value, so an integral number matches however
// it was written, which makes this a different question from whether the value
// is itself of an admitted type: an option of `1.0` is what an instance of `1`
// equals, and that instance is an integer in every dialect
inline auto type_can_equal(const sourcemeta::core::JSON::TypeSet &types,
                           const sourcemeta::core::JSON &value) -> bool {
  return (types & types_that_can_equal(value)).any();
}

// Whether every instance that can equal this value is of a type the schema
// admits, which is what leaves `type` with nothing to say that the value does
// not. Draft 3 and Draft 4 do not read a number written with a fractional part
// as an integer, so `type: "integer"` still turns away the `1.0` and the `1e0`
// that an option of `1` lets through
inline auto type_always_equals(const sourcemeta::core::JSON::TypeSet &types,
                               const sourcemeta::core::JSON &value,
                               const SchemaVocabularies &vocabularies) -> bool {
  using Type = sourcemeta::core::JSON::Type;
  if (!value.is_number()) {
    return types.test(std::to_underlying(value.type()));
  }

  // A number written with a fractional or an exponent part is stored as a real
  // or as a decimal, so a type that names every number covers each spelling,
  // and only an integral value also has an integer one to cover
  if (types.test(std::to_underlying(Type::Real)) &&
      types.test(std::to_underlying(Type::Decimal))) {
    return !value.is_integral() ||
           types.test(std::to_underlying(Type::Integer));
  }

  return value.is_integral() && types.test(std::to_underlying(Type::Integer)) &&
         integral_reals_are_integers(vocabularies);
}

// Whether the `type` of a schema says nothing its `enum` options do not, which
// is what lets the type go. Draft 3 reads a bare `any` and an empty subschema
// as holding for every instance, so neither says anything, while a subschema
// this cannot read may say something the options do not
inline auto type_is_implied_by_enum(const sourcemeta::core::JSON &type,
                                    const sourcemeta::core::JSON &options,
                                    const SchemaVocabularies &vocabularies)
    -> bool {
  if (vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3,
           SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3_HYPER})) {
    if (type.is_string() && type.to_string() == "any") {
      return true;
    }

    if (type.is_array()) {
      bool has_tautology{false};
      bool has_unknown_subschema{false};
      for (const auto &entry : type.as_array()) {
        if (entry.is_string() && entry.to_string() == "any") {
          has_tautology = true;
          break;
        }

        if (entry.is_object()) {
          if (entry.empty()) {
            has_tautology = true;
            break;
          }

          has_unknown_subschema = true;
        }
      }

      if (has_tautology) {
        return true;
      }

      if (has_unknown_subschema) {
        return false;
      }
    }
  }

  const auto types{parse_schema_type(type)};
  if (!types.any()) {
    return false;
  }

  return std::ranges::all_of(
      options.as_array(), [&types, &vocabularies](const auto &option) -> bool {
        return type_always_equals(types, option, vocabularies);
      });
}

// Whether a `type` value only consists of simple type names that can be
// parsed into a complete set of instance types. A Draft 3 union
// may contain subschemas or `any`, in which case the parsed set is an
// under-approximation that cannot be trusted. Later dialects do not give
// such forms any meaning, so the parsed set stands
inline auto is_known_type_form(const sourcemeta::core::JSON &type,
                               const SchemaVocabularies &vocabularies) -> bool {
  if (!vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3,
           SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3_HYPER})) {
    return true;
  }
  if (type.is_string()) {
    return type.to_string() != "any";
  }
  if (!type.is_array()) {
    return false;
  }
  return std::ranges::all_of(type.as_array(), [](const auto &entry) -> auto {
    return entry.is_string() && entry.to_string() != "any";
  });
}

// Whether a keyword gives the schema a name of its own. Draft 3 and Draft 4
// spell it `id`, Draft 6 onwards `$id`
inline auto names_itself(const sourcemeta::core::JSON::String &keyword,
                         const sourcemeta::core::JSON &value) -> bool {
  return (keyword == "$id" || keyword == "id") && value.is_string();
}

// Draft 3 states requiredness inside the property subschema, where it is a
// flag the parent object reads rather than an assertion about the instance
// that sits here. Collapsing a schema to the unsatisfiable one has to leave
// the flag where it is, or the parent stops asking for the property at all.
// From Draft 4 on the keyword is an array at the parent, so an array here is
// an assertion like any other
inline auto is_presence_flag(const sourcemeta::core::JSON::String &keyword,
                             const sourcemeta::core::JSON &value) -> bool {
  return keyword == "required" && value.is_boolean();
}

// What a collapse to the unsatisfiable schema leaves where it is. Naming a
// dialect says nothing of which instances a schema accepts, and a presence
// flag is read by the parent object rather than asked of the instance here
inline auto survives_collapse(const sourcemeta::core::JSON::String &keyword,
                              const sourcemeta::core::JSON &value) -> bool {
  return keyword == "$schema" || is_presence_flag(keyword, value);
}

// Whether a schema gives itself a name that something reaches by. Collapsing
// it throws the name away, and a reference that arrived by that name would
// then arrive nowhere. Names are taken away in a pass of their own, which
// rewrites what reached them into a pointer, so holding off here costs the
// canonical form nothing: the schema collapses on a later round, once the
// name it answered to is gone
inline auto
is_reached_by_name(const sourcemeta::core::JSON &schema,
                   const sourcemeta::core::SchemaFrame &frame,
                   const sourcemeta::core::SchemaFrame::Location &location)
    -> bool {
  if (!schema.is_object()) {
    return false;
  }

  for (const auto &entry : schema.as_object()) {
    if (names_itself(entry.first, entry.second)) {
      return frame.has_references_to(location.pointer);
    }
  }

  return false;
}

// Whether a subschema says that no instance can satisfy it, however the
// dialect in force spells that. A dialect whose booleans are schemas can say
// it with one, and every dialect says it the way the canonical form does once
// a rule has settled it
inline auto says_nothing_satisfies(const sourcemeta::core::JSON &schema,
                                   const SchemaVocabularies &vocabularies)
    -> bool;

// The schema that no instance can ever satisfy. Draft 3 and Draft 4 have no
// boolean schemas, so each of them has to spell it out with the negation
// keyword it offers, applied to the schema that every instance satisfies
inline auto unsatisfiable_schema(const SchemaVocabularies &vocabularies)
    -> sourcemeta::core::JSON {
  if (vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4,
           SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_4_HYPER})) {
    auto result{sourcemeta::core::JSON::make_object()};
    result.assign("not", sourcemeta::core::JSON::make_object());
    return result;
  }

  // Draft 6 does have boolean schemas, but the graph form needs a document
  // it can wrap, and a bare boolean carries neither `$schema` nor a node to
  // point at. Negating the schema that every instance satisfies says the
  // same thing in a shape the form can hold. The two modern dialects take the
  // same form, and `false_to_negation` says so too by rewriting the boolean
  // wherever one is written by hand
  if (vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_6,
           SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_7,
           SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR})) {
    auto result{sourcemeta::core::JSON::make_object()};
    result.assign("not", sourcemeta::core::JSON{true});
    return result;
  }

  if (vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3,
           SchemaVocabularies::Known::JSON_SCHEMA_DRAFT_3_HYPER})) {
    auto branches{sourcemeta::core::JSON::make_array()};
    branches.push_back(sourcemeta::core::JSON::make_object());
    auto result{sourcemeta::core::JSON::make_object()};
    result.assign("disallow", std::move(branches));
    return result;
  }

  return sourcemeta::core::JSON{false};
}

inline auto says_nothing_satisfies(const sourcemeta::core::JSON &schema,
                                   const SchemaVocabularies &vocabularies)
    -> bool {
  if (schema.is_boolean()) {
    return !schema.to_boolean();
  }

  const auto unsatisfiable{unsatisfiable_schema(vocabularies)};
  if (!schema.is_object() || !unsatisfiable.is_object()) {
    return schema == unsatisfiable;
  }

  // A schema a rule has already collapsed keeps the dialect it declared, and
  // naming a dialect says nothing of which instances a schema accepts. Any
  // other keyword beside the negation does, so it is not this schema
  std::size_t carried{0};
  for (const auto &entry : schema.as_object()) {
    if (survives_collapse(entry.first, entry.second)) {
      carried += 1;
    }
  }

  if (schema.size() - carried != unsatisfiable.size()) {
    return false;
  }

  return std::ranges::all_of(
      unsatisfiable.as_object(), [&schema](const auto &entry) -> bool {
        const auto *value{schema.try_at(entry.first)};
        return value != nullptr && *value == entry.second;
      });
}

// Collapsing a schema to the unsatisfiable one throws away every keyword it
// had, `$schema` included. A boolean cannot carry the dialect back, so the
// caller is left to reset the frame, but an object both can and must. Rewrite
// it in place rather than replacing it outright, so that the dialect the frame
// still points to stays where it is
inline auto into_unsatisfiable(sourcemeta::core::JSON &schema,
                               const sourcemeta::core::JSON &unsatisfiable)
    -> void {
  if (!unsatisfiable.is_object() || !schema.is_object()) {
    schema.into(sourcemeta::core::JSON{unsatisfiable});
    return;
  }

  std::vector<sourcemeta::core::JSON::String> superseded;
  for (const auto &entry : schema.as_object()) {
    if (!survives_collapse(entry.first, entry.second)) {
      superseded.push_back(entry.first);
    }
  }

  for (const auto &keyword : superseded) {
    schema.erase(keyword);
  }

  for (const auto &entry : unsatisfiable.as_object()) {
    schema.assign(entry.first, entry.second);
  }
}

// Walk up from a schema location, continuing as long as the traversal
// predicate returns true for each keyword type encountered. Returns a
// reference to the pointer of the ancestor where the match callback returned
// true, or nullopt if no match was found or the traversal predicate stopped
// the walk.
template <typename TraversePredicate, typename MatchCallback>
auto walk_up(const sourcemeta::core::JSON &root, const SchemaFrame &frame,
             const SchemaFrame::Location &location, const SchemaWalker &walker,
             const SchemaResolver &resolver,
             const TraversePredicate &should_continue,
             const MatchCallback &matches)
    -> std::optional<
        std::reference_wrapper<const sourcemeta::core::WeakPointer>> {
  auto current_pointer{location.pointer};
  auto current_parent{location.parent};

  while (current_parent.has_value()) {
    const auto &parent_pointer{current_parent.value()};
    const auto relative_pointer{current_pointer.resolve_from(parent_pointer)};
    assert(!relative_pointer.empty() && relative_pointer.at(0).is_property());
    const auto parent{frame.traverse(parent_pointer)};
    assert(parent.has_value());
    const auto &parent_vocabularies{
        frame.vocabularies(parent.value().get(), resolver)};
    const auto keyword_type{
        walker(relative_pointer.at(0).to_property(), parent_vocabularies).type};

    if (!should_continue(keyword_type)) {
      return std::nullopt;
    }

    if (matches(sourcemeta::core::get(root, parent_pointer),
                parent_vocabularies)) {
      return std::cref(parent.value().get().pointer);
    }

    current_pointer = parent_pointer;
    current_parent = parent.value().get().parent;
  }

  return std::nullopt;
}

template <typename MatchCallback>
auto walk_up_in_place_applicators(const sourcemeta::core::JSON &root,
                                  const SchemaFrame &frame,
                                  const SchemaFrame::Location &location,
                                  const SchemaWalker &walker,
                                  const SchemaResolver &resolver,
                                  const MatchCallback &matches)
    -> std::optional<
        std::reference_wrapper<const sourcemeta::core::WeakPointer>> {
  return walk_up(root, frame, location, walker, resolver,
                 is_in_place_applicator, matches);
}

// Walk up the in-place applicator chain of a location once, reporting whether
// any ancestor matches and collecting every scope the walk passes through on
// the way. A reference landing on any of those scopes is one that reaches this
// location without moving through the instance, which is what makes them worth
// collecting. The two answers come from the same walk because the chain and
// the predicate that bounds it are the same either way
template <typename MatchCallback>
auto walk_up_in_place_applicators_collecting_scopes(
    const sourcemeta::core::JSON &root, const SchemaFrame &frame,
    const SchemaFrame::Location &location, const SchemaWalker &walker,
    const SchemaResolver &resolver, const MatchCallback &matches,
    std::set<sourcemeta::core::WeakPointer> &scopes) -> bool {
  scopes.insert(location.pointer);
  auto current_pointer{location.pointer};
  auto current_parent{location.parent};

  while (current_parent.has_value()) {
    const auto &parent_pointer{current_parent.value()};
    const auto relative_pointer{current_pointer.resolve_from(parent_pointer)};
    assert(!relative_pointer.empty() && relative_pointer.at(0).is_property());
    const auto parent{frame.traverse(parent_pointer)};
    assert(parent.has_value());
    const auto &parent_vocabularies{
        frame.vocabularies(parent.value().get(), resolver)};
    if (!is_in_place_applicator(
            walker(relative_pointer.at(0).to_property(), parent_vocabularies)
                .type)) {
      return false;
    }

    if (matches(sourcemeta::core::get(root, parent_pointer),
                parent_vocabularies)) {
      return true;
    }

    scopes.insert(parent_pointer);
    current_pointer = parent_pointer;
    current_parent = parent.value().get().parent;
  }

  return false;
}

// Whether a dynamic reference seeking this anchor could settle on this scope.
// A `$recursiveRef` seeks no name at all, since 2019-09 picks its target by
// looking for a `$recursiveAnchor` of true rather than for an anchor it names,
// so the nameless case asks after that keyword instead. Nothing else seeks no
// name, because a `$dynamicRef` that names no anchor is framed as a plain
// reference and never reaches here, so the two never answer for each other
inline auto
declares_dynamic_anchor(const sourcemeta::core::JSON &scope,
                        const std::optional<std::string_view> &anchor) -> bool {
  if (!scope.is_object()) {
    return false;
  }

  if (!anchor.has_value()) {
    return scope.defines("$recursiveAnchor") &&
           scope.at("$recursiveAnchor").is_boolean() &&
           scope.at("$recursiveAnchor").to_boolean();
  }

  return scope.defines("$dynamicAnchor") &&
         scope.at("$dynamicAnchor").is_string() &&
         scope.at("$dynamicAnchor").to_string() == anchor.value();
}

// The lexical walk stops at a subschema nothing encloses, which is what a
// definition under `$defs` looks like. Whichever scope references that
// definition still sees the annotations it produces, so a keyword that reads
// them, such as `unevaluatedItems`, can sit on the far side of the reference.
// This repeats the walk from every scope that reaches this location through a
// reference, so such a keyword is found wherever it hides
template <typename MatchCallback>
auto walk_up_in_place_applicators_across_references(
    const sourcemeta::core::JSON &root, const SchemaFrame &frame,
    const SchemaFrame::Location &location, const SchemaWalker &walker,
    const SchemaResolver &resolver, const MatchCallback &matches) -> bool {
  std::vector<std::reference_wrapper<const SchemaFrame::Location>> pending{
      std::cref(location)};
  std::set<sourcemeta::core::WeakPointer> visited{location.pointer};

  while (!pending.empty()) {
    const auto &current{pending.back().get()};
    pending.pop_back();

    // The caller already checked the location it asked about, but a scope we
    // arrived at through a reference still has to be checked on its own
    if (current.pointer != location.pointer &&
        matches(sourcemeta::core::get(root, current.pointer),
                frame.vocabularies(current, resolver))) {
      return true;
    }

    std::set<sourcemeta::core::WeakPointer> scopes;
    if (walk_up_in_place_applicators_collecting_scopes(
            root, frame, current, walker, resolver, matches, scopes)) {
      return true;
    }

    frame.for_each_reference(
        [&](const SchemaReferenceType type,
            const sourcemeta::core::WeakPointer &origin,
            const SchemaFrame::Reference &reference) -> void {
          const auto destination{frame.traverse(reference.destination)};
          auto reaches{destination.has_value() &&
                       scopes.contains(destination.value().get().pointer)};

          // A dynamic reference settles on the outermost anchor it seeks in
          // the scope it is evaluated from, which is not the one framing wrote
          // down, so every scope declaring that anchor stands to be where it
          // lands and the keyword above it has to be read as reaching here
          if (!reaches && type == SchemaReferenceType::Dynamic) {
            for (const auto &scope : scopes) {
              if (declares_dynamic_anchor(sourcemeta::core::get(root, scope),
                                          reference.fragment)) {
                reaches = true;
                break;
              }
            }
          }

          if (!reaches) {
            return;
          }

          const auto source{frame.traverse(origin.initial())};
          if (!source.has_value() ||
              !visited.insert(source.value().get().pointer).second) {
            return;
          }

          pending.emplace_back(std::cref(source.value().get()));
        });
  }

  return false;
}

// From 2019-09 on a dialect states what counts as evaluated through
// annotations, and a keyword that a rule writes in can widen that: an explicit
// `additionalProperties` marks every member as evaluated, and an explicit
// `items` or `additionalItems` every element it reaches, which leaves an
// `unevaluatedProperties` or `unevaluatedItems` beside it or above it with
// nothing left to speak about. Such a keyword stays implicit wherever one of
// those is in scope, which is the schema itself and every in-place applicator
// that reaches it
// Whether a subschema states the keyword in a dialect that reads it as one.
// Only the vocabulary that defines it makes it mean anything: a dialect that
// never heard of it reads a member of that name as instance data, and the
// rules that answer for unknown keywords rename it out of the way
inline auto states_unevaluated(const sourcemeta::core::JSON &schema,
                               const SchemaVocabularies &vocabularies,
                               const sourcemeta::core::JSON::String &keyword)
    -> bool {
  return schema.defines(keyword) &&
         vocabularies.contains_any(
             {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
              SchemaVocabularies::Known::JSON_SCHEMA_2020_12_UNEVALUATED});
}

// Whether this expression leads this one name. An expression that reaches no
// verdict is read as leading it, since the answer lets a pattern stand on its
// own and a wrong no would let it stand where it cannot
inline auto leads_name(const sourcemeta::core::JSON::String &pattern,
                       const sourcemeta::core::JSON::String &name) -> bool {
  const auto matches{sourcemeta::core::matches_if_valid(pattern, name)};
  return !matches.has_value() ||
         matches.value() != sourcemeta::core::RegexMatchResult::NoMatch;
}

// The one name an expression leads, where it pins both ends of it to a fixed
// run of characters. Every character the run may hold stands for itself, so
// what comes back is the name itself and not a shape to match it against.
// Nothing comes back for any other expression, the ones pinning only the
// beginning included, since those lead more names than one
inline auto only_name_led_by(const sourcemeta::core::JSON::String &pattern)
    -> std::optional<sourcemeta::core::JSON::String> {
  static const std::regex EXACT{R"(^\^([a-zA-Z0-9\-_/@]*)\$$)"};
  std::smatch parts;
  if (!std::regex_match(pattern, parts, EXACT)) {
    return std::nullopt;
  }

  return parts[1].str();
}

// Whether no name at all can be led by both expressions. One that pins both
// ends leads a single name, and whether the other leads that name is asked of
// the other outright, which settles it whatever shape the other takes. Failing
// that, an expression pinning only the beginning leads only names that open
// with its run, and a name opens one way, so two that open differently share
// nothing. Anything else is read as sharing, since the answer is used to let a
// pattern stand on its own and a wrong yes would let it stand where it cannot
inline auto patterns_are_disjoint(const sourcemeta::core::JSON::String &left,
                                  const sourcemeta::core::JSON::String &right)
    -> bool {
  // Where one of them leads a single name, the whole question is whether the
  // other leads that name too, and that is asked of the name outright. This
  // needs nothing of the other expression, so it answers for every shape one
  // can take rather than only for the ones read back here
  const auto left_name{only_name_led_by(left)};
  if (left_name.has_value()) {
    return !leads_name(right, left_name.value());
  }

  const auto right_name{only_name_led_by(right)};
  if (right_name.has_value()) {
    return !leads_name(left, right_name.value());
  }

  const auto first{sourcemeta::core::to_regex(left)};
  const auto second{sourcemeta::core::to_regex(right)};
  if (!first.has_value() || !second.has_value()) {
    return false;
  }

  const auto *opening{
      std::get_if<sourcemeta::core::RegexTypePrefix>(&first.value())};
  const auto *other{
      std::get_if<sourcemeta::core::RegexTypePrefix>(&second.value())};
  if (opening == nullptr || other == nullptr) {
    return false;
  }

  return !opening->starts_with(*other) && !other->starts_with(*opening);
}

inline auto unevaluated_in_scope(
    const sourcemeta::core::JSON &schema,
    const SchemaVocabularies &vocabularies, const sourcemeta::core::JSON &root,
    const SchemaFrame &frame, const SchemaFrame::Location &location,
    const SchemaWalker &walker, const SchemaResolver &resolver,
    const sourcemeta::core::JSON::String &keyword) -> bool {
  if (states_unevaluated(schema, vocabularies, keyword)) {
    return true;
  }

  return walk_up_in_place_applicators_across_references(
      root, frame, location, walker, resolver,
      [&keyword](const sourcemeta::core::JSON &ancestor,
                 const SchemaVocabularies &ancestor_vocabularies) -> bool {
        return states_unevaluated(ancestor, ancestor_vocabularies, keyword);
      });
}

// `dependentRequired` becomes a choice between a branch that turns the member
// away and one that asks for what it depends on, so a dialect that reads the
// keyword but spells no choice has no canonical form to offer for it. The same
// goes the other way for `dependentSchemas`, whose branches assert what the
// members of an instance are. Each is asked of the document as it came in,
// before a rule can rewrite anything, so that the answer is the same whether it
// is asked there or by the rule that would carry it out
inline auto
dependent_required_without_applicator(const sourcemeta::core::JSON &schema,
                                      const SchemaVocabularies &vocabularies)
    -> bool {
  if (!schema.is_object() ||
      !vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_VALIDATION,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_VALIDATION})) {
    return false;
  }

  const auto *dependent_required{schema.try_at("dependentRequired")};
  if (dependent_required == nullptr || !dependent_required->is_object() ||
      dependent_required->empty()) {
    return false;
  }

  if (!std::ranges::any_of(
          dependent_required->as_object(),
          [](const auto &entry) -> auto { return entry.second.is_array(); })) {
    return false;
  }

  return !vocabularies.contains_any(
      {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
       SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR});
}

inline auto
dependent_schemas_without_validation(const sourcemeta::core::JSON &schema,
                                     const SchemaVocabularies &vocabularies)
    -> bool {
  if (!schema.is_object() ||
      !vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR})) {
    return false;
  }

  const auto *dependent_schemas{schema.try_at("dependentSchemas")};
  if (dependent_schemas == nullptr || !dependent_schemas->is_object() ||
      dependent_schemas->empty()) {
    return false;
  }

  return !vocabularies.contains_any(
      {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_VALIDATION,
       SchemaVocabularies::Known::JSON_SCHEMA_2020_12_VALIDATION});
}

/// The leading run of array indexes that a schema evaluates. The 2019-09
/// applicator vocabulary feeds `unevaluatedItems` from the `items` and
/// `additionalItems` annotations alone, and both of those name a prefix, so one
/// length says everything the keyword is able to read. 2020-12 renames the two
/// and adds `contains`, whose annotation names the indexes it matched rather
/// than a run of them, so what one of those evaluates is reported apart from
/// this rather than counted into the run
struct ItemReach {
  std::size_t prefix{0};
  bool every{false};
};

/// The reach of two schemas that both apply. The dialect combines the
/// annotations by keeping a boolean over any number, and otherwise the largest
/// number
inline auto wider_item_reach(const ItemReach left, const ItemReach right)
    -> ItemReach {
  if (left.every || right.every) {
    return ItemReach{.prefix = 0, .every = true};
  }

  return ItemReach{.prefix = std::max(left.prefix, right.prefix),
                   .every = false};
}

inline auto narrower_item_reach(const ItemReach left, const ItemReach right)
    -> ItemReach {
  if (left.every) {
    return right;
  }

  if (right.every) {
    return left;
  }

  return ItemReach{.prefix = std::min(left.prefix, right.prefix),
                   .every = false};
}

/// What every instance a schema accepts evaluates, and what the most generous
/// of them may evaluate. The two agree unless a branch disagrees with a sibling
struct ItemReachBounds {
  ItemReach lower;
  ItemReach upper;
};

inline auto item_reach_is_determinate(const ItemReachBounds &bounds) -> bool {
  return bounds.lower.every == bounds.upper.every &&
         bounds.lower.prefix == bounds.upper.prefix;
}

inline auto nothing_evaluated() -> ItemReachBounds {
  return ItemReachBounds{.lower = ItemReach{}, .upper = ItemReach{}};
}

inline auto everything_evaluated() -> ItemReachBounds {
  return ItemReachBounds{.lower = ItemReach{.prefix = 0, .every = true},
                         .upper = ItemReach{.prefix = 0, .every = true}};
}

/// The keyword a dialect names array positions with, and the one it names
/// whatever follows them with. Every dialect up to 2019-09 writes the positions
/// as an array under `items` and the rest under `additionalItems`. 2020-12
/// gives each shape a keyword of its own, so the positions move to
/// `prefixItems` and `items` becomes the one that speaks for the rest
struct ItemSpelling {
  sourcemeta::core::JSON::String positional;
  sourcemeta::core::JSON::String rest;
};

inline auto item_spelling_of(const SchemaVocabularies &vocabularies)
    -> ItemSpelling {
  if (vocabularies.contains(
          SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR)) {
    return ItemSpelling{.positional = "prefixItems", .rest = "items"};
  }

  return ItemSpelling{.positional = "items", .rest = "additionalItems"};
}

/// What the positional keyword of one schema object and the one that speaks for
/// the rest evaluate on their own, leaving whatever its in-place applicators
/// contribute aside. Nothing comes back where the two are spelled in a way the
/// dialect does not allow, since what such a document evaluates is not settled
inline auto stated_item_reach(const sourcemeta::core::JSON &schema,
                              const ItemSpelling &spelling)
    -> std::optional<ItemReach> {
  const auto *positions{schema.try_at(spelling.positional)};
  const auto states_rest{schema.defines(spelling.rest)};

  // 2020-12 gives the positions a keyword of their own, which takes nothing but
  // an array, and what speaks for the rest takes nothing but a single subschema
  if (spelling.positional == "prefixItems") {
    if (positions != nullptr && !positions->is_array()) {
      return std::nullopt;
    }

    // Between the positions and the rest nothing is left over, and what speaks
    // for the rest says so on its own where no positions sit before it
    if (states_rest) {
      return ItemReach{.prefix = 0, .every = true};
    }

    return positions == nullptr
               ? ItemReach{}
               : ItemReach{.prefix = positions->size(), .every = false};
  }

  if (positions == nullptr) {
    return ItemReach{};
  }

  // One keyword holds both shapes here, and a schema in that position applies
  // to every index, which the dialect lets an implementation report as a
  // boolean
  if (!positions->is_array()) {
    return ItemReach{.prefix = 0, .every = true};
  }

  // Past the positions, what speaks for the rest takes every index that is
  // left. The dialect ignores it outright when there is nothing for it to sit
  // past, which is why this reads the two together rather than each on its own
  if (states_rest) {
    return ItemReach{.prefix = 0, .every = true};
  }

  return ItemReach{.prefix = positions->size(), .every = false};
}

/// The members of an object that a schema evaluates. The 2019-09 applicator
/// vocabulary feeds `unevaluatedProperties` from the `properties`,
/// `patternProperties` and `additionalProperties` annotations, the first two of
/// which name members one at a time while the third speaks for every member
/// they leave over, so a set of names, a set of patterns and one flag say
/// everything the keyword is able to read
struct PropertyCoverage {
  std::set<sourcemeta::core::JSON::String> names;
  std::set<sourcemeta::core::JSON::String> patterns;
  bool every{false};
};

/// Gather what another schema that also applies evaluates into this coverage.
/// Unlike a reach, which is one number on a total order, a coverage is a set,
/// and the dialect reads the annotations of both schemas together, so the two
/// combine by union rather than by maximum. A schema that evaluated every
/// member leaves nothing for the names of the other to add
inline auto widen_property_coverage(PropertyCoverage &into,
                                    const PropertyCoverage &from) -> void {
  if (into.every) {
    return;
  }

  if (from.every) {
    into.names.clear();
    into.patterns.clear();
    into.every = true;
    return;
  }

  into.names.insert(from.names.cbegin(), from.names.cend());
  into.patterns.insert(from.patterns.cbegin(), from.patterns.cend());
}

/// Whether two coverages speak for the same members. A pattern takes part as
/// the string it is spelled with rather than as the names it matches, so two
/// that match the same names while reading differently are reported as
/// different. Deciding otherwise would mean comparing regular expressions for
/// equivalence, and reading them apart only ever leads to declining a rewrite
/// that would have been sound
inline auto property_coverage_equal(const PropertyCoverage &left,
                                    const PropertyCoverage &right) -> bool {
  return left.every == right.every && left.names == right.names &&
         left.patterns == right.patterns;
}

/// Keep only what both coverages speak for. A pattern counts as the string it
/// is spelled with here too, so a member that both reach by different spellings
/// drops out, which claims less than the truth and never more
inline auto narrow_property_coverage(PropertyCoverage &into,
                                     const PropertyCoverage &from) -> void {
  if (from.every) {
    return;
  }

  if (into.every) {
    into = from;
    return;
  }

  std::erase_if(into.names, [&from](const auto &name) {
    return !from.names.contains(name);
  });
  std::erase_if(into.patterns, [&from](const auto &pattern) {
    return !from.patterns.contains(pattern);
  });
}

inline auto property_coverage_is_empty(const PropertyCoverage &coverage)
    -> bool {
  return !coverage.every && coverage.names.empty() && coverage.patterns.empty();
}

/// Whether any of a set of patterns matches a name. An expression that cannot
/// be read answers nothing
inline auto
patterns_match_name(const std::set<sourcemeta::core::JSON::String> &patterns,
                    const sourcemeta::core::JSON::String &name)
    -> std::optional<bool> {
  for (const auto &pattern : patterns) {
    const auto matches{sourcemeta::core::matches_if_valid(pattern, name)};
    if (!matches.has_value() ||
        matches.value() == sourcemeta::core::RegexMatchResult::Exhausted) {
      return std::nullopt;
    }

    if (matches.value() == sourcemeta::core::RegexMatchResult::Match) {
      return true;
    }
  }

  return false;
}

/// What the `properties`, `patternProperties` and `additionalProperties` of one
/// schema object evaluate on their own, leaving whatever its in-place
/// applicators contribute aside
inline auto stated_property_coverage(const sourcemeta::core::JSON &schema)
    -> PropertyCoverage {
  // This takes every member the other two do not match, so wherever it sits the
  // three of them together speak for the whole object. That holds however it
  // reads: one that turns a member away leaves the schema failing, and a schema
  // that failed states no annotation for anything to go by
  if (schema.defines("additionalProperties")) {
    return PropertyCoverage{.names = {}, .patterns = {}, .every = true};
  }

  PropertyCoverage coverage;

  const auto *properties{schema.try_at("properties")};
  if (properties != nullptr && properties->is_object()) {
    for (const auto &entry : properties->as_object()) {
      // A member turned away outright is never there to be evaluated, and
      // never there to be left unevaluated either, so it belongs on neither
      // side of what the keyword counts
      if (entry.second.is_boolean() && !entry.second.to_boolean()) {
        continue;
      }

      coverage.names.insert(entry.first);
    }
  }

  const auto *pattern_properties{schema.try_at("patternProperties")};
  if (pattern_properties != nullptr && pattern_properties->is_object()) {
    for (const auto &entry : pattern_properties->as_object()) {
      coverage.patterns.insert(entry.first);
    }
  }

  return coverage;
}

// Copying a subschema takes along whatever it declares, and one identifier
// declared in two places names them both at once, which framing turns down
inline auto
declares_identifier_within(const SchemaFrame &frame,
                           const sourcemeta::core::WeakPointer &pointer)
    -> bool {
  return frame.any_location(
      [&pointer](const sourcemeta::core::SchemaReferenceType,
                 const std::string_view,
                 const SchemaFrame::Location &location) -> bool {
        return (location.type == SchemaFrame::LocationType::Resource ||
                location.type == SchemaFrame::LocationType::Anchor) &&
               location.pointer.starts_with(pointer);
      });
}

// A base URI is what the references inside a subschema read their own spelling
// against, so a copy cannot go without one the way it can go without a name
inline auto
declares_resource_within(const SchemaFrame &frame,
                         const sourcemeta::core::WeakPointer &pointer) -> bool {
  return frame.any_location(
      [&pointer](const sourcemeta::core::SchemaReferenceType,
                 const std::string_view,
                 const SchemaFrame::Location &location) -> bool {
        return location.type == SchemaFrame::LocationType::Resource &&
               location.pointer.starts_with(pointer);
      });
}

// Whether anything inside a subschema reads a reference of its own, which is
// what makes the base in force there matter to a copy of it
inline auto references_within(const SchemaFrame &frame,
                              const sourcemeta::core::WeakPointer &pointer)
    -> bool {
  return frame.any_reference_from(
      pointer,
      [](const sourcemeta::core::SchemaReferenceType,
         const sourcemeta::core::WeakPointer &,
         const SchemaFrame::Reference &) -> bool { return true; });
}

// Where the names inside a subschema sit, each read from the subschema itself.
// A copy drops them, since the original keeps standing and is what every name
// it declared goes on meaning
inline auto names_within(const SchemaFrame &frame,
                         const sourcemeta::core::WeakPointer &pointer)
    -> std::vector<sourcemeta::core::Pointer> {
  std::vector<sourcemeta::core::Pointer> result;
  frame.for_each_location(
      [&result, &pointer](const sourcemeta::core::SchemaReferenceType,
                          const std::string_view,
                          const SchemaFrame::Location &location) -> void {
        if (location.type == SchemaFrame::LocationType::Anchor &&
            location.pointer.starts_with(pointer)) {
          result.push_back(sourcemeta::core::to_pointer(
              location.pointer.resolve_from(pointer)));
        }
      });

  return result;
}

// Takes those names out of a copy. The pointers come from the frame, so each
// one leads to a subschema that truly declared a name, and never to a member
// that happens to be spelled the same
inline auto erase_names(sourcemeta::core::JSON &copy,
                        const std::vector<sourcemeta::core::Pointer> &names)
    -> void {
  for (const auto &name : names) {
    auto &target{sourcemeta::core::get(copy, name)};
    if (target.is_object()) {
      // A 2020-12 name is spelled either way, and the frame reports where one
      // was declared rather than which spelling declared it, so leaving the
      // other behind would hand the copy a name of its own
      target.erase("$anchor");
      target.erase("$dynamicAnchor");
    }
  }
}

// Whether a schema admits instances of the given type at all. A keyword that
// only ever speaks about one type says nothing where the type is ruled out
inline auto type_admits(const sourcemeta::core::JSON &schema,
                        const SchemaWalker &walker,
                        const SchemaVocabularies &vocabularies,
                        const std::string_view name) -> bool {
  const auto *type{schema.try_at("type")};
  if (type == nullptr) {
    return true;
  }

  // A dialect that does not state `type` leaves it an unknown keyword, and an
  // unknown keyword asks nothing of an instance, so every type still stands
  if (walker("type", vocabularies).type ==
      sourcemeta::core::SchemaKeywordType::Unknown) {
    return true;
  }

  if (type->is_string()) {
    return type->to_string() == name;
  }

  if (!type->is_array()) {
    return true;
  }

  for (const auto &entry : type->as_array()) {
    if (entry.is_string() && entry.to_string() == name) {
      return true;
    }
  }

  return false;
}

// Whether anything names a place on the way down from one subschema to
// another, the first excluded and the second included. What holds at the
// second because of where it sits holds only for arrivals that came past the
// first, and a name for anywhere in between is an arrival that did not
inline auto names_on_the_way_down(const SchemaFrame &frame,
                                  const sourcemeta::core::WeakPointer &above,
                                  const sourcemeta::core::WeakPointer &below)
    -> bool {
  for (auto length = below.size(); length > above.size(); length -= 1) {
    if (frame.has_references_to(below.slice(0, length))) {
      return true;
    }
  }

  return false;
}

/// What a schema evaluates of an array, counting both the keywords it states
/// and whatever its in-place applicators contribute. An empty result means the
/// schema holds something this pass cannot account for, and the caller declines
///
/// The set of pointers being visited is taken by value so that it names the
/// path walked to get here rather than everything seen along the way. A
/// reference that comes back round therefore contributes nothing of its own,
/// which is the least fixpoint of a cycle
inline auto item_reach_of(
    const sourcemeta::core::JSON &root, const SchemaFrame &frame,
    const SchemaWalker &walker, const SchemaResolver &resolver,
    const SchemaFrame::Location &location,
    const bool count_own_unevaluated_items,
    std::set<sourcemeta::core::Pointer> visiting,
    std::vector<sourcemeta::core::Pointer> *const branching = nullptr,
    const sourcemeta::core::Pointer &prefix = sourcemeta::core::Pointer{},
    std::vector<sourcemeta::core::Pointer> *const matching = nullptr)
    -> std::optional<ItemReachBounds> {
  const auto current{sourcemeta::core::to_pointer(location.pointer)};
  if (!visiting.insert(current).second) {
    return nothing_evaluated();
  }

  const auto &schema{sourcemeta::core::get(root, location.pointer)};
  if (!schema.is_object()) {
    return nothing_evaluated();
  }

  const auto &vocabularies{frame.vocabularies(location, resolver)};

  // Older dialects grow an implicit `items` as this very pass canonicalises
  // them, which would widen a run that has already been read, and a dialect
  // that states none of these keywords leaves them all unknown, so they ask
  // nothing of any index. Only the two dialects that feed the keyword off
  // annotations answer here
  if (!vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR})) {
    return std::nullopt;
  }

  // An `unevaluatedItems` that applies annotates every index, and when it
  // applies to no index at all every index was evaluated already. Either way a
  // schema that holds one evaluates the lot
  if (count_own_unevaluated_items && schema.defines("unevaluatedItems") &&
      vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_UNEVALUATED})) {
    return everything_evaluated();
  }

  const auto spelling{item_spelling_of(vocabularies)};

  // 2020-12 also feeds the keyword off `contains`, which annotates the indexes
  // it matched rather than a run of them, and which of those it matches is a
  // question about the instance rather than about the schema. One that matches
  // whatever it is given therefore leaves no index over. Any other is reported
  // to the caller, which reads it as a further way for one index to have been
  // evaluated rather than as part of the run. Only the ones applying wherever
  // this schema does are reported here, since a `contains` that applies only
  // when a branch holds says nothing about an index when that branch does not,
  // and one of those is reported under the branch that decides it instead
  if (spelling.positional == "prefixItems" && schema.defines("contains")) {
    const auto &matcher{schema.at("contains")};
    if (matcher.is_boolean() && matcher.to_boolean()) {
      return everything_evaluated();
    }

    if (matching == nullptr) {
      return std::nullopt;
    }

    const auto site{current.concat(sourcemeta::core::Pointer{"contains"})};
    if (!std::ranges::contains(*matching, site)) {
      matching->push_back(site);
    }
  }

  // A run of no entries applies no subschema, so it states no annotation for
  // whatever speaks for the rest to sit past, and the dialect says nothing
  // about what an absent annotation means there
  const auto *positions{schema.try_at(spelling.positional)};
  if (positions != nullptr && positions->is_array() && positions->empty()) {
    return std::nullopt;
  }

  const auto stated{stated_item_reach(schema, spelling)};
  if (!stated.has_value()) {
    return std::nullopt;
  }

  auto bounds{
      ItemReachBounds{.lower = stated.value(), .upper = stated.value()}};

  for (const auto &entry : schema.as_object()) {
    const auto keyword_type{walker(entry.first, vocabularies).type};
    const auto is_reference{keyword_type ==
                            sourcemeta::core::SchemaKeywordType::Reference};
    if (!is_in_place_applicator(keyword_type) && !is_reference) {
      continue;
    }

    // A reference stands for whatever it names
    if (entry.first == "$ref") {
      // The frame keys a reference by the pointer to the keyword that states
      // it, not by the schema that holds it
      sourcemeta::core::WeakPointer reference_location;
      reference_location.push_back(std::cref(entry.first));
      const auto target{frame.dereference(location, reference_location)};
      if (target.first != sourcemeta::core::SchemaReferenceType::Static ||
          !target.second.has_value()) {
        return std::nullopt;
      }

      // A reference applies wherever the schema stating it does, so a
      // `contains` it reaches is as unconditional as one stated here
      const auto &target_location{target.second.value().get()};
      const auto nested{item_reach_of(
          root, frame, walker, resolver, target_location, true, visiting,
          branching, sourcemeta::core::to_pointer(target_location.pointer),
          matching)};
      if (!nested.has_value()) {
        return std::nullopt;
      }

      bounds.lower = wider_item_reach(bounds.lower, nested.value().lower);
      bounds.upper = wider_item_reach(bounds.upper, nested.value().upper);
      continue;
    }

    // Every branch of an `allOf` has to hold, so everything any of them
    // evaluates is evaluated
    if (entry.first == "allOf" && entry.second.is_array()) {
      for (std::size_t index = 0; index < entry.second.size(); index += 1) {
        const auto branch_pointer{
            current.concat(sourcemeta::core::Pointer{"allOf", index})};
        const auto branch{
            frame.traverse(sourcemeta::core::to_weak_pointer(branch_pointer))};
        if (!branch.has_value()) {
          return std::nullopt;
        }

        const auto nested{item_reach_of(
            root, frame, walker, resolver, branch.value().get(), true, visiting,
            branching, prefix.concat(sourcemeta::core::Pointer{"allOf", index}),
            matching)};
        if (!nested.has_value()) {
          return std::nullopt;
        }

        bounds.lower = wider_item_reach(bounds.lower, nested.value().lower);
        bounds.upper = wider_item_reach(bounds.upper, nested.value().upper);
      }

      continue;
    }

    // Whatever a `not` holds had to fail for the schema to hold, and a schema
    // that failed states no annotation at all
    if (entry.first == "not") {
      continue;
    }

    // Whether `if` holds decides which of the other two applies, and a failed
    // `if` states no annotation of its own, so the two cases reach differently.
    // Both are reported through the `if` that chooses between them, and neither
    // says anything here. Without an `if` neither of them has any effect at all
    if (entry.first == "then" || entry.first == "else") {
      continue;
    }

    if (entry.first == "if") {
      const auto chooser_pointer{
          current.concat(sourcemeta::core::Pointer{"if"})};
      const auto chooser{
          frame.traverse(sourcemeta::core::to_weak_pointer(chooser_pointer))};
      if (!chooser.has_value()) {
        return std::nullopt;
      }

      // An `if` with nothing to choose between is read only for the annotations
      // it states, and one that states none reads the same whether it holds or
      // not, so it cannot be told apart and need not be
      if (!schema.defines("then") && !schema.defines("else")) {
        const auto nested{item_reach_of(root, frame, walker, resolver,
                                        chooser.value().get(), true, visiting)};
        if (nested.has_value() && !nested.value().upper.every &&
            nested.value().upper.prefix == 0) {
          continue;
        }
      }

      if (branching == nullptr) {
        return std::nullopt;
      }

      const auto set{prefix.concat(sourcemeta::core::Pointer{entry.first})};
      if (!std::ranges::contains(*branching, set)) {
        branching->push_back(set);
      }

      continue;
    }

    // Branches that all reach the same distance reach that far whichever of
    // them holds, so there is nothing here to tell apart. Exactly one `oneOf`
    // branch holds and that one reaches it, while at least one `anyOf` branch
    // holds and the furthest of several equal distances is that same distance.
    // Otherwise which of them holds decides how far the reach goes, and only
    // the schema the caller asked about has somewhere to put the keyword, so
    // the caller is told. Moving the keyword past a `oneOf` asks each branch
    // to answer for it too, which is to make them stricter, and that changes
    // how many of them hold, while holding one `anyOf` branch is enough and
    // stays enough of branches each asked to answer for the keyword as well
    if ((entry.first == "oneOf" || entry.first == "anyOf") &&
        entry.second.is_array() && !entry.second.empty()) {
      std::optional<ItemReach> shared;
      for (std::size_t index = 0; index < entry.second.size(); index += 1) {
        const auto branch_pointer{
            current.concat(sourcemeta::core::Pointer{entry.first, index})};
        const auto branch{
            frame.traverse(sourcemeta::core::to_weak_pointer(branch_pointer))};
        if (!branch.has_value()) {
          return std::nullopt;
        }

        const auto nested{item_reach_of(root, frame, walker, resolver,
                                        branch.value().get(), true, visiting)};
        if (!nested.has_value() || !item_reach_is_determinate(nested.value()) ||
            (shared.has_value() &&
             (shared.value().every != nested.value().lower.every ||
              shared.value().prefix != nested.value().lower.prefix))) {
          shared.reset();
          break;
        }

        if (!shared.has_value()) {
          shared = nested.value().lower;
        }
      }

      if (shared.has_value()) {
        bounds.lower = wider_item_reach(bounds.lower, shared.value());
        bounds.upper = wider_item_reach(bounds.upper, shared.value());
        continue;
      }

      if (branching == nullptr) {
        return std::nullopt;
      }

      const auto set{prefix.concat(sourcemeta::core::Pointer{entry.first})};
      if (!std::ranges::contains(*branching, set)) {
        branching->push_back(set);
      }

      continue;
    }

    return std::nullopt;
  }

  return bounds;
}

/// What a schema evaluates of an object, counting both the keywords it states
/// and whatever its in-place applicators contribute. An empty result means the
/// schema holds something this pass cannot account for, and the caller
/// declines. The clauses below answer for the same keywords, and in the same
/// way, as the ones `item_reach_of` answers for above, the one difference being
/// that a coverage grows by union where a reach grows by maximum
///
/// The set of pointers being visited is taken by value so that it names the
/// path walked to get here rather than everything seen along the way. A
/// reference that comes back round therefore contributes nothing of its own,
/// which is the least fixpoint of a cycle
inline auto property_coverage_of(
    const sourcemeta::core::JSON &root, const SchemaFrame &frame,
    const SchemaWalker &walker, const SchemaResolver &resolver,
    const SchemaFrame::Location &location,
    const bool count_own_unevaluated_properties,
    std::set<sourcemeta::core::Pointer> visiting,
    std::vector<sourcemeta::core::Pointer> *const branching = nullptr,
    const sourcemeta::core::Pointer &prefix = sourcemeta::core::Pointer{})
    -> std::optional<PropertyCoverage> {
  const auto current{sourcemeta::core::to_pointer(location.pointer)};
  if (!visiting.insert(current).second) {
    return PropertyCoverage{};
  }

  const auto &schema{sourcemeta::core::get(root, location.pointer)};
  if (!schema.is_object()) {
    return PropertyCoverage{};
  }

  const auto &vocabularies{frame.vocabularies(location, resolver)};

  // Older dialects grow an implicit `additionalProperties` as this very pass
  // canonicalises them, which would widen a coverage that has already been
  // read, so only the dialects that state the keyword answer here
  if (!vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_APPLICATOR})) {
    return std::nullopt;
  }

  // An `unevaluatedProperties` that applies annotates every member it reaches,
  // and when it applies to no member at all every member was evaluated
  // already. Either way a schema that holds one evaluates the lot
  if (count_own_unevaluated_properties &&
      schema.defines("unevaluatedProperties") &&
      vocabularies.contains_any(
          {SchemaVocabularies::Known::JSON_SCHEMA_2019_09_APPLICATOR,
           SchemaVocabularies::Known::JSON_SCHEMA_2020_12_UNEVALUATED})) {
    return PropertyCoverage{.names = {}, .patterns = {}, .every = true};
  }

  auto coverage{stated_property_coverage(schema)};

  for (const auto &entry : schema.as_object()) {
    const auto keyword_type{walker(entry.first, vocabularies).type};
    const auto is_reference{keyword_type ==
                            sourcemeta::core::SchemaKeywordType::Reference};
    if (!is_in_place_applicator(keyword_type) && !is_reference) {
      continue;
    }

    // A reference stands for whatever it names
    if (entry.first == "$ref") {
      // The frame keys a reference by the pointer to the keyword that states
      // it, not by the schema that holds it
      sourcemeta::core::WeakPointer reference_location;
      reference_location.push_back(std::cref(entry.first));
      const auto target{frame.dereference(location, reference_location)};
      if (target.first != sourcemeta::core::SchemaReferenceType::Static ||
          !target.second.has_value()) {
        return std::nullopt;
      }

      const auto &target_location{target.second.value().get()};
      const auto nested{property_coverage_of(
          root, frame, walker, resolver, target_location, true, visiting,
          branching, sourcemeta::core::to_pointer(target_location.pointer))};
      if (!nested.has_value()) {
        return std::nullopt;
      }

      widen_property_coverage(coverage, nested.value());
      continue;
    }

    // Every branch of an `allOf` has to hold, so everything any of them
    // evaluates is evaluated
    if (entry.first == "allOf" && entry.second.is_array()) {
      for (std::size_t index = 0; index < entry.second.size(); index += 1) {
        const auto branch_pointer{
            current.concat(sourcemeta::core::Pointer{"allOf", index})};
        const auto branch{
            frame.traverse(sourcemeta::core::to_weak_pointer(branch_pointer))};
        if (!branch.has_value()) {
          return std::nullopt;
        }

        const auto nested{property_coverage_of(
            root, frame, walker, resolver, branch.value().get(), true, visiting,
            branching,
            prefix.concat(sourcemeta::core::Pointer{"allOf", index}))};
        if (!nested.has_value()) {
          return std::nullopt;
        }

        widen_property_coverage(coverage, nested.value());
      }

      continue;
    }

    // Whatever a `not` holds had to fail for the schema to hold, and a schema
    // that failed states no annotation at all
    if (entry.first == "not") {
      continue;
    }

    // Whether `if` holds decides which of the other two applies, and a failed
    // `if` states no annotation of its own, so the two cases cover different
    // members. Both are reported through the `if` that chooses between them,
    // and neither says anything here. Without an `if` neither of them has any
    // effect at all
    if (entry.first == "then" || entry.first == "else") {
      continue;
    }

    if (entry.first == "if") {
      const auto chooser_pointer{
          current.concat(sourcemeta::core::Pointer{"if"})};
      const auto chooser{
          frame.traverse(sourcemeta::core::to_weak_pointer(chooser_pointer))};
      if (!chooser.has_value()) {
        return std::nullopt;
      }

      // An `if` with nothing to choose between is read only for the annotations
      // it states, and one that states none reads the same whether it holds or
      // not, so it cannot be told apart and need not be
      if (!schema.defines("then") && !schema.defines("else")) {
        const auto nested{property_coverage_of(root, frame, walker, resolver,
                                               chooser.value().get(), true,
                                               visiting)};
        if (nested.has_value() && property_coverage_is_empty(nested.value())) {
          continue;
        }
      }

      if (branching == nullptr) {
        return std::nullopt;
      }

      const auto set{prefix.concat(sourcemeta::core::Pointer{entry.first})};
      if (!std::ranges::contains(*branching, set)) {
        branching->push_back(set);
      }

      continue;
    }

    // Branches that all cover the same members cover that much whichever of
    // them holds, so there is nothing here to tell apart. Exactly one `oneOf`
    // branch holds and that one covers it, while at least one `anyOf` branch
    // holds and a union of sets that are all the same is that same set.
    // Otherwise which of them holds decides what the coverage takes in, and
    // only the caller has somewhere to put the keyword, so the caller is told
    if ((entry.first == "oneOf" || entry.first == "anyOf") &&
        entry.second.is_array() && !entry.second.empty()) {
      std::optional<PropertyCoverage> shared;
      for (std::size_t index = 0; index < entry.second.size(); index += 1) {
        const auto branch_pointer{
            current.concat(sourcemeta::core::Pointer{entry.first, index})};
        const auto branch{
            frame.traverse(sourcemeta::core::to_weak_pointer(branch_pointer))};
        if (!branch.has_value()) {
          return std::nullopt;
        }

        const auto nested{property_coverage_of(root, frame, walker, resolver,
                                               branch.value().get(), true,
                                               visiting)};
        if (!nested.has_value() ||
            (shared.has_value() &&
             !property_coverage_equal(shared.value(), nested.value()))) {
          shared.reset();
          break;
        }

        if (!shared.has_value()) {
          shared = nested;
        }
      }

      if (shared.has_value()) {
        widen_property_coverage(coverage, shared.value());
        continue;
      }

      if (branching == nullptr) {
        return std::nullopt;
      }

      const auto set{prefix.concat(sourcemeta::core::Pointer{entry.first})};
      if (!std::ranges::contains(*branching, set)) {
        branching->push_back(set);
      }

      continue;
    }

    return std::nullopt;
  }

  return coverage;
}

/// One schema a witness is made of. A witness may take several, since what
/// decides a run can sit inside something that is itself only sometimes applied
struct WitnessTerm {
  sourcemeta::core::JSON schema{sourcemeta::core::JSON::make_object()};
  bool negated{false};
};

/// A witness to a leading run of indexes being evaluated: the schemas that all
/// have to hold, and how far the run goes when they do
struct ReachWitness {
  std::vector<WitnessTerm> terms;
  ItemReach reach;
};

/// A `contains` that excuses whichever indexes it matched, and the schemas that
/// all have to hold for it to excuse anything at all. One stated beside the
/// keyword, or reached from there by a reference or an `allOf`, applies
/// wherever the keyword does and so states no terms. The site is named rather
/// than copied, since whether it may be copied is a question about where it is
/// going
struct ReachMatcher {
  std::vector<WitnessTerm> terms;
  sourcemeta::core::Pointer pointer;
  sourcemeta::core::JSON schema{sourcemeta::core::JSON::make_object()};
};

/// Read a schema as one term of a witness. A term is copied wherever an index
/// it answers for is spoken about, so one carrying a base of its own would
/// spell that base as many times over, while a name it declares can be dropped
/// from each copy: the original keeps standing and is what that name goes on
/// meaning
inline auto
witness_term(const sourcemeta::core::JSON &root, const SchemaFrame &frame,
             const sourcemeta::core::Pointer &pointer, const bool negated,
             const SchemaFrame::Location &destination, WitnessTerm &term)
    -> bool {
  const auto region{sourcemeta::core::to_weak_pointer(pointer)};
  if (declares_resource_within(frame, region)) {
    return false;
  }

  // A copy stands beside the keyword, where a relative reference reads itself
  // against the base in force there. A branch reading its own against another
  // base would name something else once copied, so one carrying a reference at
  // all stays where it is. A branch carrying none reads nothing to go wrong
  const auto located{frame.traverse(region)};
  if (!located.has_value()) {
    return false;
  }

  if (located.value().get().base != destination.base &&
      references_within(frame, region)) {
    return false;
  }

  // A copy is read under the dialect in force where it lands, so a branch
  // speaking another one would have every keyword it states weighed by
  // vocabularies that were never its own, and a keyword none of them know
  // asks nothing at all
  if (located.value().get().dialect != destination.dialect) {
    return false;
  }

  // A branch that holds the schema object being rewritten holds the keyword
  // too, so a copy of it would state the keyword again a level further down,
  // and the pass would answer the same question of the copy without end
  if (destination.pointer.starts_with(region)) {
    return false;
  }

  term.schema = sourcemeta::core::get(root, pointer);
  term.negated = negated;
  erase_names(term.schema, names_within(frame, region));
  return true;
}

/// Take a schema object's branching apart into the schemas that decide it, so
/// that each index can be spoken for on its own. Asking the question index by
/// index is what keeps the answer growing with the sum of the sets of branches
/// rather than their product: whether an index is evaluated is a question about
/// one position, and reaching that far is a disjunction over the branches that
/// do, which a schema can spell out directly. Branches holding branches of
/// their own are read the same way, a term at a time, since what a branch
/// reaches then rests on its own branches holding as well
inline auto collect_reach_witnesses(
    const sourcemeta::core::JSON &root, const SchemaFrame &frame,
    const SchemaWalker &walker, const SchemaResolver &resolver,
    const std::vector<sourcemeta::core::Pointer> &branching,
    const std::vector<WitnessTerm> &context,
    const SchemaFrame::Location &destination,
    const std::set<sourcemeta::core::Pointer> &collecting,
    std::vector<ReachWitness> &witnesses, ItemReach &unconditional,
    std::vector<ReachMatcher> &matchers) -> bool {
  for (const auto &set : branching) {
    if (set.empty() || !set.at(set.size() - 1).is_property()) {
      return false;
    }

    // A set that turns up while it is already being read is one a reference
    // came back round to. Reading it again settles nothing, and treating it as
    // reaching no index would understate the run and so narrow what the keyword
    // stands for, which leaves the schema as it is
    //
    // The path is what each set is read against, so a set stands only against
    // the ones it hangs off. Two sets beside each other are no cycle, however
    // many references meet at either of them
    auto path{collecting};
    if (!path.insert(set).second) {
      return false;
    }

    // A condition answers for itself: what it and its consequent reach counts
    // exactly when it holds, and what its alternative reaches counts exactly
    // when it does not
    const auto conditional{set.at(set.size() - 1).to_property() == "if"};
    std::vector<std::pair<sourcemeta::core::Pointer, bool>> sides;
    if (conditional) {
      sides.emplace_back(set, false);
      sides.emplace_back(set, true);
    } else {
      const auto &branches{sourcemeta::core::get(root, set)};
      if (!branches.is_array()) {
        return false;
      }

      for (std::size_t index = 0; index < branches.size(); index += 1) {
        sides.emplace_back(set.concat(index), false);
      }
    }

    std::optional<ItemReach> common;
    for (const auto &side : sides) {
      WitnessTerm term;
      if (!witness_term(root, frame, side.first, side.second, destination,
                        term)) {
        return false;
      }

      auto terms{context};
      terms.push_back(term);

      // A successful condition states what it says itself, and its consequent
      // says the rest, so the two are read together under the one witness
      std::vector<sourcemeta::core::Pointer> parts;
      if (!conditional) {
        parts.push_back(side.first);
      } else if (side.second) {
        parts.push_back(
            set.initial().concat(sourcemeta::core::Pointer{"else"}));
      } else {
        parts.push_back(side.first);
        parts.push_back(
            set.initial().concat(sourcemeta::core::Pointer{"then"}));
      }

      ItemReach reach;
      for (const auto &part : parts) {
        const auto located{
            frame.traverse(sourcemeta::core::to_weak_pointer(part))};
        if (!located.has_value()) {
          continue;
        }

        // A `contains` reached here excuses an index only where this side
        // holds, which is what the terms in force say, so each is reported
        // under them rather than on its own
        std::vector<sourcemeta::core::Pointer> inner;
        std::vector<sourcemeta::core::Pointer> sites;
        const auto nested{item_reach_of(root, frame, walker, resolver,
                                        located.value().get(), true, {}, &inner,
                                        part, &sites)};
        if (!nested.has_value() || !item_reach_is_determinate(nested.value())) {
          return false;
        }

        for (const auto &site : sites) {
          matchers.push_back(ReachMatcher{.terms = terms, .pointer = site});
        }

        reach = wider_item_reach(reach, nested.value().lower);
        if (!inner.empty() &&
            !collect_reach_witnesses(root, frame, walker, resolver, inner,
                                     terms, destination, path, witnesses, reach,
                                     matchers)) {
          return false;
        }
      }

      common = common.has_value() ? narrower_item_reach(common.value(), reach)
                                  : reach;

      // A side that reaches no index answers for no position, so nothing ever
      // asks whether it holds
      if (reach.every || reach.prefix > 0) {
        witnesses.push_back({.terms = std::move(terms), .reach = reach});
      }
    }

    // One side of a set always applies, and every one of them reaches as far as
    // they all reach, so that much is reached whichever do
    if (common.has_value()) {
      unconditional = wider_item_reach(unconditional, common.value());
    }
  }

  return true;
}

/// A witness to a run of members counting as evaluated: the schemas that all
/// have to hold, and the members they answer for when they do
struct CoverageWitness {
  std::vector<WitnessTerm> terms;
  PropertyCoverage coverage;
};

/// Take a schema object's branching apart into the schemas that decide it, so
/// that each member can be spoken for on its own. Asking the question member by
/// member is what keeps the answer growing with the sum of the sets of branches
/// rather than their product: whether a member is covered is a question about
/// one name, and membership of a union of sets is a disjunction, which a schema
/// can spell out directly. Branches holding branches of their own are read the
/// same way, a term at a time, since what a branch covers then rests on its own
/// branches holding as well
inline auto collect_property_witnesses(
    const sourcemeta::core::JSON &root, const SchemaFrame &frame,
    const SchemaWalker &walker, const SchemaResolver &resolver,
    const std::vector<sourcemeta::core::Pointer> &branching,
    const std::vector<WitnessTerm> &context,
    const SchemaFrame::Location &destination,
    const std::set<sourcemeta::core::Pointer> &collecting,
    std::vector<CoverageWitness> &witnesses, PropertyCoverage &unconditional)
    -> bool {
  for (const auto &set : branching) {
    if (set.empty() || !set.at(set.size() - 1).is_property()) {
      return false;
    }

    // A set that turns up while it is already being read is one a reference
    // came back round to. Reading it again settles nothing, and treating it as
    // covering no member would understate what the branches cover and so narrow
    // what the keyword stands for, which leaves the schema as it is
    //
    // The path is what each set is read against, so a set stands only against
    // the ones it hangs off. Two sets beside each other are no cycle, however
    // many references meet at either of them
    auto path{collecting};
    if (!path.insert(set).second) {
      return false;
    }

    // A condition answers for itself: what it and its consequent cover counts
    // exactly when it holds, and what its alternative covers counts exactly
    // when it does not
    const auto conditional{set.at(set.size() - 1).to_property() == "if"};
    std::vector<std::pair<sourcemeta::core::Pointer, bool>> sides;
    if (conditional) {
      sides.emplace_back(set, false);
      sides.emplace_back(set, true);
    } else {
      const auto &branches{sourcemeta::core::get(root, set)};
      if (!branches.is_array()) {
        return false;
      }

      for (std::size_t index = 0; index < branches.size(); index += 1) {
        sides.emplace_back(set.concat(index), false);
      }
    }

    std::optional<PropertyCoverage> common;
    for (const auto &side : sides) {
      WitnessTerm term;
      if (!witness_term(root, frame, side.first, side.second, destination,
                        term)) {
        return false;
      }

      auto terms{context};
      terms.push_back(term);

      // A successful condition states what it says itself, and its consequent
      // says the rest, so the two are read together under the one witness
      std::vector<sourcemeta::core::Pointer> parts;
      if (!conditional) {
        parts.push_back(side.first);
      } else if (side.second) {
        parts.push_back(
            set.initial().concat(sourcemeta::core::Pointer{"else"}));
      } else {
        parts.push_back(side.first);
        parts.push_back(
            set.initial().concat(sourcemeta::core::Pointer{"then"}));
      }

      PropertyCoverage coverage;
      for (const auto &part : parts) {
        const auto located{
            frame.traverse(sourcemeta::core::to_weak_pointer(part))};
        if (!located.has_value()) {
          continue;
        }

        std::vector<sourcemeta::core::Pointer> inner;
        const auto nested{property_coverage_of(root, frame, walker, resolver,
                                               located.value().get(), true, {},
                                               &inner, part)};
        if (!nested.has_value()) {
          return false;
        }

        widen_property_coverage(coverage, nested.value());
        if (!inner.empty() && !collect_property_witnesses(
                                  root, frame, walker, resolver, inner, terms,
                                  destination, path, witnesses, coverage)) {
          return false;
        }
      }

      if (common.has_value()) {
        narrow_property_coverage(common.value(), coverage);
      } else {
        common = coverage;
      }

      // A side that covers nothing answers for no member, so nothing ever asks
      // whether it holds
      if (!property_coverage_is_empty(coverage)) {
        witnesses.push_back({.terms = std::move(terms), .coverage = coverage});
      }
    }

    // One side of a set always applies, and every one of them covers what they
    // all cover, so that much is covered whichever do
    if (common.has_value()) {
      widen_property_coverage(unconditional, common.value());
    }
  }

  return true;
}

// `x-format-assertion` only ever speaks about a `format` written in the same
// schema object, so whatever receives `format` has to receive this with it.
// Parting the two turns an assertion back into an annotation, and the schema
// that comes out accepts what the one going in refuses. The marker moves
// rather than being copied, so it is still annotated once
inline auto move_format_assertion(const sourcemeta::core::JSON &from,
                                  sourcemeta::core::JSON &into) -> bool {
  if (!from.is_object() || !into.is_object() || !into.defines("format")) {
    return false;
  }

  const auto *assertion{from.try_at("x-format-assertion")};
  if (assertion == nullptr) {
    return false;
  }

  into.assign("x-format-assertion", *assertion);
  return true;
}

#define ONLY_CONTINUE_IF(condition)                                            \
  if (!(condition)) {                                                          \
    return false;                                                              \
  }

#endif
