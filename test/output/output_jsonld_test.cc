#include <sourcemeta/blaze/compiler.h>
#include <sourcemeta/blaze/evaluator.h>
#include <sourcemeta/blaze/output.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonld.h>
#include <sourcemeta/core/jsonpointer.h>
#include <sourcemeta/core/jsonschema.h>
#include <sourcemeta/core/test.h>

#include <array>         // std::array
#include <optional>      // std::optional
#include <string_view>   // std::string_view
#include <unordered_set> // std::unordered_set
#include <variant>       // std::get, std::holds_alternative

#define EXPECT_JSON_LD_VALUE(schema, instance, expected)                       \
  {                                                                            \
    sourcemeta::blaze::Tweaks tweaks;                                          \
    tweaks.annotations =                                                       \
        std::unordered_set<sourcemeta::core::JSON::StringView>(                \
            sourcemeta::blaze::JSONLD_KEYWORDS.begin(),                        \
            sourcemeta::blaze::JSONLD_KEYWORDS.end());                         \
    sourcemeta::blaze::Tweaks jump_tweaks;                                     \
    jump_tweaks.annotations = tweaks.annotations;                              \
    jump_tweaks.target_inline_threshold = 0;                                   \
    const auto schema_template{sourcemeta::blaze::compile(                     \
        (schema), sourcemeta::core::schema_walker,                             \
        sourcemeta::core::schema_resolver,                                     \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};         \
    const auto jump_template{sourcemeta::blaze::compile(                       \
        (schema), sourcemeta::core::schema_walker,                             \
        sourcemeta::core::schema_resolver,                                     \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", jump_tweaks)};    \
    const auto exhaustive_template{sourcemeta::blaze::compile(                 \
        (schema), sourcemeta::core::schema_walker,                             \
        sourcemeta::core::schema_resolver,                                     \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::Exhaustive, "", "", "", tweaks)};             \
    sourcemeta::blaze::Evaluator evaluator;                                    \
    const auto outcome{                                                        \
        sourcemeta::blaze::jsonld(evaluator, schema_template, (instance))};    \
    const auto jump_outcome{                                                   \
        sourcemeta::blaze::jsonld(evaluator, jump_template, (instance))};      \
    const auto exhaustive_outcome{sourcemeta::blaze::jsonld(                   \
        evaluator, exhaustive_template, (instance))};                          \
    EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(outcome));      \
    const auto &document{std::get<sourcemeta::core::JSON>(outcome)};           \
    EXPECT_EQ(document, (expected));                                           \
    EXPECT_TRUE(sourcemeta::core::jsonld_is_expanded(document));               \
    EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(jump_outcome)); \
    const auto &jump_document{std::get<sourcemeta::core::JSON>(jump_outcome)}; \
    EXPECT_EQ(jump_document, (expected));                                      \
    EXPECT_TRUE(sourcemeta::core::jsonld_is_expanded(jump_document));          \
    EXPECT_TRUE(                                                               \
        std::holds_alternative<sourcemeta::core::JSON>(exhaustive_outcome));   \
    const auto &exhaustive_document{                                           \
        std::get<sourcemeta::core::JSON>(exhaustive_outcome)};                 \
    EXPECT_EQ(exhaustive_document, (expected));                                \
    EXPECT_TRUE(sourcemeta::core::jsonld_is_expanded(exhaustive_document));    \
  }

#define EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER(                         \
    resolver, schema, instance, expected_instance_location, expected_facet,    \
    expected_message, expected_schema_location)                                \
  {                                                                            \
    sourcemeta::blaze::Tweaks tweaks;                                          \
    tweaks.annotations =                                                       \
        std::unordered_set<sourcemeta::core::JSON::StringView>(                \
            sourcemeta::blaze::JSONLD_KEYWORDS.begin(),                        \
            sourcemeta::blaze::JSONLD_KEYWORDS.end());                         \
    sourcemeta::blaze::Tweaks jump_tweaks;                                     \
    jump_tweaks.annotations = tweaks.annotations;                              \
    jump_tweaks.target_inline_threshold = 0;                                   \
    const auto schema_template{sourcemeta::blaze::compile(                     \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};         \
    const auto jump_template{sourcemeta::blaze::compile(                       \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", jump_tweaks)};    \
    const auto exhaustive_template{sourcemeta::blaze::compile(                 \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::Exhaustive, "", "", "", tweaks)};             \
    sourcemeta::blaze::Evaluator evaluator;                                    \
    const std::array<sourcemeta::blaze::JSONLDOutcome, 3> outcomes{            \
        {sourcemeta::blaze::jsonld(evaluator, schema_template, (instance)),    \
         sourcemeta::blaze::jsonld(evaluator, jump_template, (instance)),      \
         sourcemeta::blaze::jsonld(evaluator, exhaustive_template,             \
                                   (instance))}};                              \
    for (const auto &outcome : outcomes) {                                     \
      EXPECT_TRUE(                                                             \
          std::holds_alternative<sourcemeta::blaze::JSONLDResolutionError>(    \
              outcome));                                                       \
      const auto &error{                                                       \
          std::get<sourcemeta::blaze::JSONLDResolutionError>(outcome)};        \
      EXPECT_EQ(sourcemeta::core::to_string(error.instance_location),          \
                (expected_instance_location));                                 \
      EXPECT_EQ(error.facet, (expected_facet));                                \
      EXPECT_EQ(error.message, (expected_message));                            \
      EXPECT_EQ(error.schema_location, (expected_schema_location));            \
      EXPECT_FALSE(error.conflicting_schema_location.has_value());             \
      EXPECT_FALSE(error.inert_override_location.has_value());                 \
    }                                                                          \
  }

#define EXPECT_JSON_LD_RESOLUTION_ERROR(                                       \
    schema, instance, expected_instance_location, expected_facet,              \
    expected_message, expected_schema_location)                                \
  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER(                               \
      sourcemeta::core::schema_resolver, schema, instance,                     \
      expected_instance_location, expected_facet, expected_message,            \
      expected_schema_location)

#define EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER_AND_CONFLICT(            \
    resolver, schema, instance, expected_instance_location, expected_facet,    \
    expected_message, expected_schema_location,                                \
    expected_conflicting_schema_location)                                      \
  {                                                                            \
    sourcemeta::blaze::Tweaks tweaks;                                          \
    tweaks.annotations =                                                       \
        std::unordered_set<sourcemeta::core::JSON::StringView>(                \
            sourcemeta::blaze::JSONLD_KEYWORDS.begin(),                        \
            sourcemeta::blaze::JSONLD_KEYWORDS.end());                         \
    sourcemeta::blaze::Tweaks jump_tweaks;                                     \
    jump_tweaks.annotations = tweaks.annotations;                              \
    jump_tweaks.target_inline_threshold = 0;                                   \
    const auto schema_template{sourcemeta::blaze::compile(                     \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};         \
    const auto jump_template{sourcemeta::blaze::compile(                       \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", jump_tweaks)};    \
    const auto exhaustive_template{sourcemeta::blaze::compile(                 \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::Exhaustive, "", "", "", tweaks)};             \
    sourcemeta::blaze::Evaluator evaluator;                                    \
    const std::array<sourcemeta::blaze::JSONLDOutcome, 3> outcomes{            \
        {sourcemeta::blaze::jsonld(evaluator, schema_template, (instance)),    \
         sourcemeta::blaze::jsonld(evaluator, jump_template, (instance)),      \
         sourcemeta::blaze::jsonld(evaluator, exhaustive_template,             \
                                   (instance))}};                              \
    for (const auto &outcome : outcomes) {                                     \
      EXPECT_TRUE(                                                             \
          std::holds_alternative<sourcemeta::blaze::JSONLDResolutionError>(    \
              outcome));                                                       \
      const auto &error{                                                       \
          std::get<sourcemeta::blaze::JSONLDResolutionError>(outcome)};        \
      EXPECT_EQ(sourcemeta::core::to_string(error.instance_location),          \
                (expected_instance_location));                                 \
      EXPECT_EQ(error.facet, (expected_facet));                                \
      EXPECT_EQ(error.message, (expected_message));                            \
      EXPECT_EQ(error.schema_location, (expected_schema_location));            \
      EXPECT_TRUE(error.conflicting_schema_location.has_value());              \
      EXPECT_EQ(error.conflicting_schema_location.value(),                     \
                (expected_conflicting_schema_location));                       \
      EXPECT_FALSE(error.inert_override_location.has_value());                 \
    }                                                                          \
  }

#define EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(                         \
    schema, instance, expected_instance_location, expected_facet,              \
    expected_message, expected_schema_location,                                \
    expected_conflicting_schema_location)                                      \
  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER_AND_CONFLICT(                  \
      sourcemeta::core::schema_resolver, schema, instance,                     \
      expected_instance_location, expected_facet, expected_message,            \
      expected_schema_location, expected_conflicting_schema_location)

#define EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER_AND_INERT_OVERRIDE(      \
    resolver, schema, instance, expected_instance_location, expected_facet,    \
    expected_message, expected_schema_location,                                \
    expected_conflicting_schema_location, expected_inert_override_location)    \
  {                                                                            \
    sourcemeta::blaze::Tweaks tweaks;                                          \
    tweaks.annotations =                                                       \
        std::unordered_set<sourcemeta::core::JSON::StringView>(                \
            sourcemeta::blaze::JSONLD_KEYWORDS.begin(),                        \
            sourcemeta::blaze::JSONLD_KEYWORDS.end());                         \
    sourcemeta::blaze::Tweaks jump_tweaks;                                     \
    jump_tweaks.annotations = tweaks.annotations;                              \
    jump_tweaks.target_inline_threshold = 0;                                   \
    const auto schema_template{sourcemeta::blaze::compile(                     \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};         \
    const auto jump_template{sourcemeta::blaze::compile(                       \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::FastValidation, "", "", "", jump_tweaks)};    \
    const auto exhaustive_template{sourcemeta::blaze::compile(                 \
        (schema), sourcemeta::core::schema_walker, (resolver),                 \
        sourcemeta::blaze::default_schema_compiler,                            \
        sourcemeta::blaze::Mode::Exhaustive, "", "", "", tweaks)};             \
    sourcemeta::blaze::Evaluator evaluator;                                    \
    const std::array<sourcemeta::blaze::JSONLDOutcome, 3> outcomes{            \
        {sourcemeta::blaze::jsonld(evaluator, schema_template, (instance)),    \
         sourcemeta::blaze::jsonld(evaluator, jump_template, (instance)),      \
         sourcemeta::blaze::jsonld(evaluator, exhaustive_template,             \
                                   (instance))}};                              \
    for (const auto &outcome : outcomes) {                                     \
      EXPECT_TRUE(                                                             \
          std::holds_alternative<sourcemeta::blaze::JSONLDResolutionError>(    \
              outcome));                                                       \
      const auto &error{                                                       \
          std::get<sourcemeta::blaze::JSONLDResolutionError>(outcome)};        \
      EXPECT_EQ(sourcemeta::core::to_string(error.instance_location),          \
                (expected_instance_location));                                 \
      EXPECT_EQ(error.facet, (expected_facet));                                \
      EXPECT_EQ(error.message, (expected_message));                            \
      EXPECT_EQ(error.schema_location, (expected_schema_location));            \
      EXPECT_TRUE(error.conflicting_schema_location.has_value());              \
      EXPECT_EQ(error.conflicting_schema_location.value(),                     \
                (expected_conflicting_schema_location));                       \
      EXPECT_TRUE(error.inert_override_location.has_value());                  \
      EXPECT_EQ(error.inert_override_location.value(),                         \
                (expected_inert_override_location));                           \
    }                                                                          \
  }

#define EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(                   \
    schema, instance, expected_instance_location, expected_facet,              \
    expected_message, expected_schema_location,                                \
    expected_conflicting_schema_location, expected_inert_override_location)    \
  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER_AND_INERT_OVERRIDE(            \
      sourcemeta::core::schema_resolver, schema, instance,                     \
      expected_instance_location, expected_facet, expected_message,            \
      expected_schema_location, expected_conflicting_schema_location,          \
      expected_inert_override_location)

// The outcome this macro hands back is the name of the reference it declares,
// which cannot be parenthesized
// NOLINTBEGIN(bugprone-macro-parentheses)
#define EXPECT_JSON_LD_INVALID(schema, instance, destination)                  \
  sourcemeta::blaze::Tweaks tweaks;                                            \
  tweaks.annotations = std::unordered_set<sourcemeta::core::JSON::StringView>( \
      sourcemeta::blaze::JSONLD_KEYWORDS.begin(),                              \
      sourcemeta::blaze::JSONLD_KEYWORDS.end());                               \
  sourcemeta::blaze::Tweaks jump_tweaks;                                       \
  jump_tweaks.annotations = tweaks.annotations;                                \
  jump_tweaks.target_inline_threshold = 0;                                     \
  const auto schema_template{sourcemeta::blaze::compile(                       \
      (schema), sourcemeta::core::schema_walker,                               \
      sourcemeta::core::schema_resolver,                                       \
      sourcemeta::blaze::default_schema_compiler,                              \
      sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};           \
  const auto jump_template{sourcemeta::blaze::compile(                         \
      (schema), sourcemeta::core::schema_walker,                               \
      sourcemeta::core::schema_resolver,                                       \
      sourcemeta::blaze::default_schema_compiler,                              \
      sourcemeta::blaze::Mode::FastValidation, "", "", "", jump_tweaks)};      \
  const auto exhaustive_template{sourcemeta::blaze::compile(                   \
      (schema), sourcemeta::core::schema_walker,                               \
      sourcemeta::core::schema_resolver,                                       \
      sourcemeta::blaze::default_schema_compiler,                              \
      sourcemeta::blaze::Mode::Exhaustive, "", "", "", tweaks)};               \
  sourcemeta::blaze::Evaluator evaluator;                                      \
  const auto outcome{                                                          \
      sourcemeta::blaze::jsonld(evaluator, schema_template, (instance))};      \
  const auto jump_outcome{                                                     \
      sourcemeta::blaze::jsonld(evaluator, jump_template, (instance))};        \
  const auto exhaustive_outcome{                                               \
      sourcemeta::blaze::jsonld(evaluator, exhaustive_template, (instance))};  \
  EXPECT_TRUE(                                                                 \
      std::holds_alternative<sourcemeta::blaze::JSONLDInvalid>(outcome));      \
  EXPECT_TRUE(                                                                 \
      std::holds_alternative<sourcemeta::blaze::JSONLDInvalid>(jump_outcome)); \
  EXPECT_TRUE(std::holds_alternative<sourcemeta::blaze::JSONLDInvalid>(        \
      exhaustive_outcome));                                                    \
  const auto &destination{std::get<sourcemeta::blaze::JSONLDInvalid>(outcome)};
// NOLINTEND(bugprone-macro-parentheses)

#define EXPECT_JSON_LD_ERROR(errors, index, expected_instance_location,        \
                             expected_evaluate_path, expected_schema_location, \
                             expected_message)                                 \
  EXPECT_TRUE((index) < (errors).size());                                      \
  EXPECT_EQ((errors).at(index).message, (expected_message));                   \
  EXPECT_EQ(sourcemeta::core::to_string((errors).at(index).instance_location), \
            (expected_instance_location));                                     \
  EXPECT_EQ(sourcemeta::core::to_string((errors).at(index).evaluate_path),     \
            (expected_evaluate_path));                                         \
  EXPECT_EQ((errors).at(index).schema_location.get(),                          \
            (expected_schema_location));

static auto test_resolver(std::string_view identifier)
    -> sourcemeta::core::SchemaResolverResult {
  if (identifier == "https://example.com/remote") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/remote",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "x-jsonld-datatype": "https://example.com/A"
    })JSON");
  }

  return sourcemeta::core::schema_resolver(identifier);
}

TEST(JSONLD_node_type_and_property_ids) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Person",
    "properties": {
      "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" },
      "email": { "type": "string", "x-jsonld-id": "https://schema.org/email" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "name": "Ada", "email": "ada@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Person" ],
      "https://schema.org/email": [ { "@value": "ada@example.com" } ],
      "https://schema.org/name": [ { "@value": "Ada" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_multiple_types_via_array) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": [
      "https://schema.org/Person",
      "https://schema.org/Agent"
    ],
    "properties": {
      "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Agent", "https://schema.org/Person" ],
      "https://schema.org/name": [ { "@value": "Ada" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_types_merge_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "allOf": [
      { "x-jsonld-type": "https://schema.org/Person" },
      { "x-jsonld-type": "https://schema.org/Agent" }
    ],
    "properties": {
      "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Agent", "https://schema.org/Person" ],
      "https://schema.org/name": [ { "@value": "Ada" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_types_dedup_via_ref_diamond) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "agent": { "x-jsonld-type": "https://schema.org/Agent" },
      "person": {
        "allOf": [ { "$ref": "#/$defs/agent" } ],
        "x-jsonld-type": "https://schema.org/Person"
      }
    },
    "type": "object",
    "allOf": [ { "$ref": "#/$defs/agent" }, { "$ref": "#/$defs/person" } ]
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Agent", "https://schema.org/Person" ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_inherited_through_ref) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "person": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Person",
        "properties": {
          "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
        }
      }
    },
    "type": "object",
    "properties": {
      "author": {
        "$ref": "#/$defs/person",
        "x-jsonld-id": "https://schema.org/author"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "author": { "name": "Ada" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/author": [
        {
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Ada" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_recursive_ref) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "node": {
        "type": "object",
        "x-jsonld-type": "https://example.com/Node",
        "properties": {
          "value": {
            "type": "string",
            "x-jsonld-id": "https://example.com/value"
          },
          "next": {
            "$ref": "#/$defs/node",
            "x-jsonld-id": "https://example.com/next"
          }
        }
      }
    },
    "$ref": "#/$defs/node"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({
    "value": "a",
    "next": { "value": "b", "next": { "value": "c" } }
  })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://example.com/Node" ],
      "https://example.com/next": [
        {
          "@type": [ "https://example.com/Node" ],
          "https://example.com/next": [
            {
              "@type": [ "https://example.com/Node" ],
              "https://example.com/value": [ { "@value": "c" } ]
            }
          ],
          "https://example.com/value": [ { "@value": "b" } ]
        }
      ],
      "https://example.com/value": [ { "@value": "a" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_array_of_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "friends": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/knows",
        "items": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Person",
          "properties": {
            "name": {
              "type": "string",
              "x-jsonld-id": "https://schema.org/name"
            }
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "friends": [ { "name": "Ada" }, { "name": "Bob" } ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/knows": [
        {
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Ada" } ]
        },
        {
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Bob" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_conditional_then_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "identifier": {
        "if": { "type": "string" },
        "then": { "x-jsonld-id": "https://schema.org/name" },
        "else": { "x-jsonld-id": "https://schema.org/identifier" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "identifier": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_conditional_else_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "identifier": {
        "if": { "type": "string" },
        "then": { "x-jsonld-id": "https://schema.org/name" },
        "else": { "x-jsonld-id": "https://schema.org/identifier" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "identifier": 42 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/identifier": [ { "@value": 42 } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_oneof_only_matching_branch_survives) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "value": {
        "oneOf": [
          { "type": "integer", "x-jsonld-id": "https://schema.org/age" },
          { "type": "string", "x-jsonld-id": "https://schema.org/name" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "value": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_anyof_failed_branch_nested_annotations_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "payment": {
        "x-jsonld-id": "https://schema.org/payment",
        "anyOf": [
          {
            "properties": {
              "amount": {
                "x-jsonld-id": "https://schema.org/wrongPredicate",
                "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
              },
              "kind": {
                "type": "number",
                "minimum": 5,
                "maximum": 10,
                "multipleOf": 2
              }
            }
          },
          {
            "properties": {
              "amount": { "x-jsonld-id": "https://schema.org/rightPredicate" }
            }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "payment": { "amount": "hi", "kind": 999 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/payment": [
        {
          "https://schema.org/rightPredicate": [ { "@value": "hi" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_anyof_failed_branch_nested_annotations_dropped_cheap_sibling) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "payment": {
        "x-jsonld-id": "https://schema.org/payment",
        "anyOf": [
          {
            "properties": {
              "amount": {
                "x-jsonld-id": "https://schema.org/wrongPredicate",
                "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
              },
              "kind": { "const": 4 }
            }
          },
          {
            "properties": {
              "amount": { "x-jsonld-id": "https://schema.org/rightPredicate" }
            }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "payment": { "amount": "hi", "kind": 999 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/payment": [
        {
          "https://schema.org/rightPredicate": [ { "@value": "hi" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_standalone_node_without_edge) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "author": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Person",
        "properties": {
          "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "author": { "name": "Ada" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Person" ],
      "https://schema.org/name": [ { "@value": "Ada" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_invalid_instance_returns_validation_errors) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Person",
    "properties": {
      "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
    },
    "required": [ "name" ]
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_INVALID(schema, instance, errors);

  EXPECT_EQ(errors.size(), 1);
  EXPECT_JSON_LD_ERROR(errors, 0, "", "/required", "#/required",
                       "The value was expected to be an object that defines "
                       "the property \"name\"");
}

TEST(JSONLD_type_on_literal_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "code": {
        "type": "string",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "code": "abc" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/code", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/code/x-jsonld-type");
}

TEST(JSONLD_non_string_id_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "name": { "x-jsonld-id": 42 } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/name", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/name/x-jsonld-id");
}

TEST(JSONLD_relative_id_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "name": { "x-jsonld-id": "name" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/name", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/name/x-jsonld-id");
}

TEST(JSONLD_empty_type_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": ""
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_type_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": {
        "type": "array",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "tags": [ "a", "b" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/tags", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/tags/x-jsonld-type");
}

TEST(JSONLD_no_annotations_yields_empty_document) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "name": { "type": "string" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_null_value_produces_no_triple) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_falsy_scalar_literals_are_kept) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "active": { "x-jsonld-id": "https://schema.org/active" },
      "count": { "x-jsonld-id": "https://schema.org/count" },
      "label": { "x-jsonld-id": "https://schema.org/label" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "active": false, "count": 0, "label": "" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/active": [ { "@value": false } ],
      "https://schema.org/count": [ { "@value": 0 } ],
      "https://schema.org/label": [ { "@value": "" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_native_scalar_types) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "s": { "x-jsonld-id": "https://schema.org/s" },
      "i": { "x-jsonld-id": "https://schema.org/i" },
      "f": { "x-jsonld-id": "https://schema.org/f" },
      "b": { "x-jsonld-id": "https://schema.org/b" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "s": "x", "i": 5, "f": 1.5, "b": true })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/b": [ { "@value": true } ],
      "https://schema.org/f": [ { "@value": 1.5 } ],
      "https://schema.org/i": [ { "@value": 5 } ],
      "https://schema.org/s": [ { "@value": "x" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_multiple_predicates_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "label": {
        "type": "string",
        "allOf": [
          { "x-jsonld-id": "https://schema.org/name" },
          { "x-jsonld-id": "http://www.w3.org/2000/01/rdf-schema#label" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "label": "Hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "http://www.w3.org/2000/01/rdf-schema#label": [ { "@value": "Hi" } ],
      "https://schema.org/name": [ { "@value": "Hi" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_two_properties_same_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "firstName": { "x-jsonld-id": "https://schema.org/name" },
      "lastName": { "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "firstName": "Ada", "lastName": "Lovelace" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        { "@value": "Ada" },
        { "@value": "Lovelace" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_edge_dedup_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": {
        "allOf": [
          { "x-jsonld-id": "https://schema.org/name" },
          { "x-jsonld-id": "https://schema.org/name" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_empty_array_property_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": { "type": "array", "x-jsonld-id": "https://schema.org/keywords" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "tags": [] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_empty_type_array_is_untyped_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": [],
    "properties": {
      "name": { "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_empty_type_array_on_empty_object_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": []
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_typed_root_with_empty_instance) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Person"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/Person" ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_absent_described_property) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "x-jsonld-id": "https://schema.org/name" },
      "email": { "x-jsonld-id": "https://schema.org/email" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_property_names_annotation_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "propertyNames": { "x-jsonld-id": "https://schema.org/name" }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "a": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_unicode_value_preserved) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada 日本語" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada 日本語" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_array_of_scalars_emits_native_literals) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": { "type": "array", "x-jsonld-id": "https://schema.org/keywords" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "tags": [ "a", "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/keywords": [
        { "@value": "a" },
        { "@value": "b" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_annotation_under_not_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "not": { "type": "integer", "x-jsonld-id": "https://schema.org/bad" }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "v": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_additional_properties_map_to_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "additionalProperties": { "x-jsonld-id": "https://schema.org/extra" }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a": "1", "b": "2" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/extra": [
        { "@value": "1" },
        { "@value": "2" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_non_http_iri_schemes_accepted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "urn:example:Thing",
    "properties": {
      "id": { "x-jsonld-id": "tag:example.com,2024:id" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "id": "x" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "urn:example:Thing" ],
      "tag:example.com,2024:id": [ { "@value": "x" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_array_with_empty_element_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": [ "https://schema.org/A", "" ]
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_object_edge_without_described_children_is_empty_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "addr": { "type": "object", "x-jsonld-id": "https://schema.org/address" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "addr": { "street": "x" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/address": [ {} ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_dynamic_ref_recursive_tree) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/tree",
    "$dynamicAnchor": "node",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Node",
    "properties": {
      "kids": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/child",
        "items": { "$dynamicRef": "#node" }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({
    "kids": [ { "kids": [] } ]
  })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Node" ],
      "https://schema.org/child": [
        { "@type": [ "https://schema.org/Node" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_unevaluated_properties_map_to_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a": { "x-jsonld-id": "https://schema.org/a" }
    },
    "unevaluatedProperties": { "x-jsonld-id": "https://schema.org/rest" }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a": "1", "b": "2" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [ { "@value": "1" } ],
      "https://schema.org/rest": [ { "@value": "2" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_property_name_requiring_pointer_escape) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a/b": { "x-jsonld-id": "https://schema.org/ab" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a/b": "x" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/ab": [ { "@value": "x" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_resolution_error_location_is_pointer_escaped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a~b": { "x-jsonld-type": "https://schema.org/T" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a~b": "x" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/a~0b", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/a~0b/x-jsonld-type");
}

TEST(JSONLD_id_keyword_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "name": { "x-jsonld-id": "@id" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/name", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/name/x-jsonld-id");
}

TEST(JSONLD_number_precision_preserved) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "big": { "x-jsonld-id": "https://schema.org/b" },
      "neg": { "x-jsonld-id": "https://schema.org/n" },
      "frac": { "x-jsonld-id": "https://schema.org/f" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "big": 1000000000000000000, "neg": -42, "frac": 0.1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/b": [ { "@value": 1000000000000000000 } ],
      "https://schema.org/f": [ { "@value": 0.1 } ],
      "https://schema.org/n": [ { "@value": -42 } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_array_of_numbers_and_booleans) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "nums": { "type": "array", "x-jsonld-id": "https://schema.org/n" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "nums": [ 1, 2, true ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/n": [
        { "@value": 1 },
        { "@value": 2 },
        { "@value": true }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_null_element_in_array_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": { "type": "array", "x-jsonld-id": "https://schema.org/k" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "tags": [ "a", null, "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/k": [ { "@value": "a" }, { "@value": "b" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_boolean_subschema_and_closed_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "x-jsonld-id": "https://schema.org/name" },
      "x": true
    },
    "additionalProperties": false
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada", "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_anchor_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "n": { "$anchor": "nm", "x-jsonld-id": "https://schema.org/name" }
    },
    "type": "object",
    "properties": { "name": { "$ref": "#nm" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_items_2019_09) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "type": "object",
    "properties": {
      "p": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/p",
        "items": { "x-jsonld-type": "https://schema.org/Item" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "p": [ {}, {} ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/p": [
        { "@type": [ "https://schema.org/Item" ] },
        { "@type": [ "https://schema.org/Item" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_recursive_ref_2019_09) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2019-09/schema",
    "$id": "https://example.com/r",
    "$recursiveAnchor": true,
    "type": "object",
    "x-jsonld-type": "https://schema.org/N",
    "properties": {
      "c": { "$recursiveRef": "#", "x-jsonld-id": "https://schema.org/c" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "c": { "c": {} } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/N" ],
      "https://schema.org/c": [
        {
          "@type": [ "https://schema.org/N" ],
          "https://schema.org/c": [ { "@type": [ "https://schema.org/N" ] } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_const_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "kind": { "const": "book", "x-jsonld-id": "https://schema.org/kind" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "kind": "book" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/kind": [ { "@value": "book" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_property_names_type_annotation_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "propertyNames": { "x-jsonld-type": "https://schema.org/T" }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "a": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_empty_property_name) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "": { "x-jsonld-id": "https://schema.org/empty" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "": "x" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/empty": [ { "@value": "x" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_unicode_property_name) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "名前": { "x-jsonld-id": "https://schema.org/name" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "名前": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "Ada" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_contains_subschema_types) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "list": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/list",
        "contains": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Item"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "list": [ { "a": 1 }, { "b": 2 } ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/list": [
        { "@type": [ "https://schema.org/Item" ] },
        { "@type": [ "https://schema.org/Item" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_nested_array_flattens_as_set) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "m": { "type": "array", "x-jsonld-id": "https://schema.org/m" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "m": [ [ "a" ], [ "b" ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/m": [ { "@value": "a" }, { "@value": "b" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_deeply_nested_array_flattens_as_set) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "m": { "type": "array", "x-jsonld-id": "https://schema.org/m" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "m": [ [ [ "a" ], [ "b" ] ], [ "c" ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/m": [
        { "@value": "a" },
        { "@value": "b" },
        { "@value": "c" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_edge_on_object_root_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-id": "https://schema.org/name",
    "x-jsonld-type": "https://schema.org/Person"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to the document root",
      "#/x-jsonld-id");
}

TEST(JSONLD_edge_on_array_root_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "x-jsonld-id": "https://schema.org/items"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON([ "a", "b" ])JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to the document root",
      "#/x-jsonld-id");
}

TEST(JSONLD_instance_value_object_keys_are_not_special) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": { "x-jsonld-id": "https://schema.org/v" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "v": { "@value": "x", "@type": "y" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/v": [ {} ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_edge_on_scalar_root_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-id": "https://schema.org/name"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON("Ada")JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to the document root",
      "#/x-jsonld-id");
}

TEST(JSONLD_polymorphic_oneof_selects_object_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "oneOf": [
          {
            "type": "object",
            "x-jsonld-type": "https://schema.org/A",
            "properties": {
              "x": { "x-jsonld-id": "https://schema.org/x" }
            }
          },
          { "type": "string", "x-jsonld-id": "https://schema.org/label" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "v": { "x": "hi" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/A" ],
      "https://schema.org/x": [ { "@value": "hi" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_pattern_properties_map_to_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "patternProperties": {
      "^x": { "x-jsonld-id": "https://schema.org/x" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x1": "a", "y": "b" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "a" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_array_with_duplicates_deduped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": [
      "https://schema.org/A",
      "https://schema.org/A"
    ]
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/A" ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_on_number_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "n": { "x-jsonld-type": "https://schema.org/T" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "n": 5 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/n", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/n/x-jsonld-type");
}

TEST(JSONLD_non_string_type_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": 123
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_whitespace_iri_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-id": " https://example.com/p" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/x/x-jsonld-id");
}

TEST(JSONLD_complex_iri_accepted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "https://u@ex.com:8080/p?q=1#f" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://u@ex.com:8080/p?q=1#f": [ { "@value": "v" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_id_and_type_merge_across_allof_branches) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "author": {
        "allOf": [
          { "x-jsonld-id": "https://schema.org/author" },
          { "type": "object", "x-jsonld-type": "https://schema.org/Person" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "author": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/author": [
        { "@type": [ "https://schema.org/Person" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_tuple_items_default_to_literals) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "t": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/t",
        "prefixItems": [ { "type": "string" } ],
        "items": { "type": "integer" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "t": [ "a", 1, 2 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/t": [
        { "@value": "a" },
        { "@value": 1 },
        { "@value": 2 }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_unwhitelisted_keyword_is_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "d": {
        "x-jsonld-id": "https://schema.org/d",
        "x-jsonld-context": "https://schema.org/"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "d": "2024-01-01" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/d": [ { "@value": "2024-01-01" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_evaluator_reused_across_calls) {
  sourcemeta::blaze::Tweaks tweaks;
  tweaks.annotations = std::unordered_set<sourcemeta::core::JSON::StringView>{
      "x-jsonld-id", "x-jsonld-type"};

  const auto schema_first{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "a": { "x-jsonld-id": "https://schema.org/a" } }
  })JSON")};
  const auto schema_second{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Person"
  })JSON")};

  const auto template_first{sourcemeta::blaze::compile(
      schema_first, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};
  const auto template_second{sourcemeta::blaze::compile(
      schema_second, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};

  const auto instance_first{
      sourcemeta::core::parse_json(R"JSON({ "a": "x" })JSON")};
  const auto instance_second{sourcemeta::core::parse_json(R"JSON({})JSON")};

  sourcemeta::blaze::Evaluator evaluator;

  const auto outcome_first{
      sourcemeta::blaze::jsonld(evaluator, template_first, instance_first)};
  const auto outcome_second{
      sourcemeta::blaze::jsonld(evaluator, template_second, instance_second)};

  EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(outcome_first));
  EXPECT_EQ(std::get<sourcemeta::core::JSON>(outcome_first),
            sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/a": [ { "@value": "x" } ] }
  ])JSON"));

  EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(outcome_second));
  EXPECT_EQ(std::get<sourcemeta::core::JSON>(outcome_second),
            sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/Person" ] }
  ])JSON"));
}

TEST(JSONLD_anyof_multiple_matching_branches_merge_types) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "anyOf": [
          { "x-jsonld-type": "https://schema.org/A" },
          { "x-jsonld-type": "https://schema.org/B" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "v": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/A", "https://schema.org/B" ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_ref_chain) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "c": { "x-jsonld-type": "https://schema.org/C" },
      "b": { "$ref": "#/$defs/c" },
      "a": { "$ref": "#/$defs/b" }
    },
    "type": "object",
    "properties": { "x": { "$ref": "#/$defs/a" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/C" ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_int64_max_preserved) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "n": { "x-jsonld-id": "https://schema.org/n" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "n": 9223372036854775807 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/n": [ { "@value": 9223372036854775807 } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_overlapping_property_definitions_merge_edges) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x1": { "x-jsonld-id": "https://schema.org/a" }
    },
    "patternProperties": {
      "^x": { "x-jsonld-id": "https://schema.org/b" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x1": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [ { "@value": "v" } ],
      "https://schema.org/b": [ { "@value": "v" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_dependent_schemas) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "cc": { "x-jsonld-id": "https://schema.org/cc" }
    },
    "dependentSchemas": {
      "cc": {
        "properties": {
          "exp": { "x-jsonld-id": "https://schema.org/exp" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "cc": "1234", "exp": "12/25" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/cc": [ { "@value": "1234" } ],
      "https://schema.org/exp": [ { "@value": "12/25" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_ref_with_escaped_pointer) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "a/b": { "x-jsonld-type": "https://schema.org/T" }
    },
    "type": "object",
    "properties": { "x": { "$ref": "#/$defs/a~1b" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/T" ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_edge_on_collection_element_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "pair": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/pair",
        "prefixItems": [ { "x-jsonld-id": "https://schema.org/first" } ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "pair": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/pair/0", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to an array element",
      "#/properties/pair/prefixItems/0/x-jsonld-id");
}

TEST(JSONLD_array_of_undescribed_objects_with_described_children) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "friends": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/knows",
        "items": {
          "type": "object",
          "properties": {
            "name": {
              "type": "string",
              "x-jsonld-id": "https://schema.org/name"
            }
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "friends": [ { "name": "Ada" }, { "name": "Bob" } ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/knows": [
        { "https://schema.org/name": [ { "@value": "Ada" } ] },
        { "https://schema.org/name": [ { "@value": "Bob" } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_explicit) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "dob": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/birthDate",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "dob": "1990-05-15" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/birthDate": [
        {
          "@value": "1990-05-15",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_non_iri_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-datatype": 42 } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_datatype_on_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "obj": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/obj", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/properties/obj/x-jsonld-datatype");
}

TEST(JSONLD_datatype_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "allOf": [
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date" },
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype");
}

TEST(JSONLD_language_tagged_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "greeting": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/name",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "greeting": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [ { "@value": "hello", "@language": "en" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_invalid_tag_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-language": "en-" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_direction_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "text": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/text",
        "x-jsonld-direction": "rtl"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "text": "abc" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/text": [ { "@value": "abc", "@direction": "rtl" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_direction_invalid_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-direction": "up" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      R"(The value of x-jsonld-direction must be "ltr" or "rtl")",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_json_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "blob": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/data",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "blob": "raw" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/data": [ { "@value": "raw", "@type": "@json" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_wraps_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "data": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/data",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "data": { "a": 1, "b": [ 2, 3 ] } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/data": [
        { "@value": { "a": 1, "b": [ 2, 3 ] }, "@type": "@json" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_edge) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "parent": {
        "type": "object",
        "x-jsonld-reverse": "https://schema.org/children",
        "x-jsonld-type": "https://schema.org/Person"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "parent": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/children": [
          { "@type": [ "https://schema.org/Person" ] }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_non_iri_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-reverse": 42 } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-reverse must be an absolute IRI",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_reverse_on_root_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-reverse": "https://schema.org/x"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to the document root",
      "#/x-jsonld-reverse");
}

TEST(JSONLD_graph_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-graph": true,
    "properties": {
      "member": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/member",
        "x-jsonld-type": "https://schema.org/Person"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "member": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@graph": [
        {
          "https://schema.org/member": [
            { "@type": [ "https://schema.org/Person" ] }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_on_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-graph": true } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Graph,
      "A JSON-LD graph flag can only be assigned to an object value",
      "#/properties/x/x-jsonld-graph");
}

TEST(JSONLD_datatype_without_edge_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2024-01-01" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_absent_property_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_number_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "n": {
        "type": "integer",
        "x-jsonld-id": "https://schema.org/n",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#int"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "n": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/n": [
        { "@value": "5", "@type": "http://www.w3.org/2001/XMLSchema#int" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_idempotent_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date" },
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2024-01-01" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2024-01-01",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_datatype_whitespace_iri_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-datatype": " http://example.com/d" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_language_complex_tag) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "zh-Hant-HK"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "text" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": "text", "@language": "zh-Hant-HK" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_empty_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-language": "" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_language_non_string_keyword_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-language": 5 } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_language_on_number_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "https://schema.org/x", "x-jsonld-language": "en" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "A JSON-LD language can only be assigned to a string value",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_language_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "A JSON-LD language can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_direction_uppercase_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-direction": "LTR" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      R"(The value of x-jsonld-direction must be "ltr" or "rtl")",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_direction_on_boolean_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "https://schema.org/x", "x-jsonld-direction": "rtl" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": true })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      "A JSON-LD direction can only be assigned to a string value",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_language_and_direction_i18n_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "ar",
        "x-jsonld-direction": "rtl"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "hello", "@language": "ar", "@direction": "rtl" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_and_language_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot carry a language or direction",
      "#/properties/x/x-jsonld-datatype", "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_datatype_and_direction_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
        "x-jsonld-direction": "ltr"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot carry a language or direction",
      "#/properties/x/x-jsonld-datatype", "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_json_and_datatype_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_json_and_language_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_json_false_is_a_plain_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": false
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "v" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_on_number_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "integer",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": 5, "@type": "@json" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_non_boolean_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-json": "yes" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "The value of x-jsonld-json must be a boolean",
      "#/properties/x/x-jsonld-json");
}

TEST(JSONLD_json_wraps_array) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "raw": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/raw",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "raw": [ 1, "two", { "k": true } ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/raw": [
        { "@value": [ 1, "two", { "k": true } ], "@type": "@json" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_false_is_a_plain_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-graph": false,
    "properties": {
      "member": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/member",
        "x-jsonld-type": "https://schema.org/Person"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "member": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/member": [
        { "@type": [ "https://schema.org/Person" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_with_type) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Dataset",
    "x-jsonld-graph": true,
    "properties": {
      "member": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/member",
        "x-jsonld-type": "https://schema.org/Person"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "member": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Dataset" ],
      "@graph": [
        {
          "https://schema.org/member": [
            { "@type": [ "https://schema.org/Person" ] }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-graph": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Graph,
      "A JSON-LD graph flag can only be assigned to an object value",
      "#/properties/x/x-jsonld-graph");
}

TEST(JSONLD_graph_non_boolean_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-graph": "true"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Graph,
      "The value of x-jsonld-graph must be a boolean", "#/x-jsonld-graph");
}

TEST(JSONLD_reverse_and_forward_same_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "rel": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/knows",
        "x-jsonld-reverse": "https://schema.org/knows",
        "x-jsonld-type": "https://schema.org/Person"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "rel": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/knows": [
        { "@type": [ "https://schema.org/Person" ] }
      ],
      "@reverse": {
        "https://schema.org/knows": [
          { "@type": [ "https://schema.org/Person" ] }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_dedup_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "rel": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Person",
        "allOf": [
          { "x-jsonld-reverse": "https://schema.org/knows" },
          { "x-jsonld-reverse": "https://schema.org/knows" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "rel": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/knows": [
          { "@type": [ "https://schema.org/Person" ] }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_on_array_element_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "pair": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/pair",
        "prefixItems": [ { "x-jsonld-reverse": "https://schema.org/first" } ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "pair": [ {} ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/pair/0", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to an array element",
      "#/properties/pair/prefixItems/0/x-jsonld-reverse");
}

TEST(JSONLD_reverse_to_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "string", "x-jsonld-reverse": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_reverse_to_array_of_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "authors": {
        "type": "array",
        "x-jsonld-reverse": "https://schema.org/author",
        "items": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Person"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "authors": [ {}, {} ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/author": [
          { "@type": [ "https://schema.org/Person" ] },
          { "@type": [ "https://schema.org/Person" ] }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_to_array_with_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "array", "x-jsonld-reverse": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ {}, "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_reverse_to_array_with_nested_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "array", "x-jsonld-reverse": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ {} ] ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_type_and_datatype_on_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "https://schema.org/Thing",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_type_and_datatype_on_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "https://schema.org/Thing",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_datatype_under_not_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "not": {
          "type": "integer",
          "x-jsonld-id": "https://schema.org/bad",
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#int"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "v": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_in_oneof_only_matching_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "oneOf": [
          {
            "type": "integer",
            "x-jsonld-id": "https://schema.org/count",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#int"
          },
          { "type": "string", "x-jsonld-id": "https://schema.org/name" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "v": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/name": [ { "@value": "hi" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_in_then_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "if": { "type": "string" },
        "then": {
          "x-jsonld-id": "https://schema.org/name",
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "v": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#string"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_and_language_across_allof_branches_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date" },
          { "x-jsonld-language": "en" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot carry a language or direction",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-language");
}

TEST(JSONLD_type_and_datatype_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "https://schema.org/Thing",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_id_and_reverse_different_predicates) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "rel": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/a",
        "x-jsonld-reverse": "https://schema.org/b",
        "x-jsonld-type": "https://schema.org/Person"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "rel": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [
        { "@type": [ "https://schema.org/Person" ] }
      ],
      "@reverse": {
        "https://schema.org/b": [
          { "@type": [ "https://schema.org/Person" ] }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_to_empty_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "object", "x-jsonld-reverse": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@reverse": { "https://schema.org/name": [ {} ] } }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_nested_under_edge) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "dataset": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/dataset",
        "x-jsonld-graph": true,
        "properties": {
          "member": {
            "type": "object",
            "x-jsonld-id": "https://schema.org/member",
            "x-jsonld-type": "https://schema.org/Person"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "dataset": { "member": {} } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/dataset": [
        {
          "@graph": [
            {
              "https://schema.org/member": [
                { "@type": [ "https://schema.org/Person" ] }
              ]
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "https://schema.org/x", "x-jsonld-language": "en" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_on_null_root_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "x-jsonld-type": "https://schema.org/Thing"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON(null)JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_reverse_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-reverse": "https://schema.org/hasPart" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_direction_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-direction": "rtl"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "https://schema.org/x", "x-jsonld-graph": true }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_set_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_on_null_keeps_sibling_property) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a": {
        "x-jsonld-id": "https://schema.org/a",
        "x-jsonld-type": "https://schema.org/Thing"
      },
      "b": { "x-jsonld-id": "https://schema.org/b" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a": null, "b": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/b": [ { "@value": "hi" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_multiple_facets_on_null_are_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "https://schema.org/Thing",
        "x-jsonld-graph": true,
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_on_null_through_reference_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "thing": { "x-jsonld-type": "https://schema.org/Thing" }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_on_null_array_element_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "items": { "x-jsonld-language": "en" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "hi", null ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": "hi", "@language": "en" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_with_type_on_null_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_datatype_relative_iri_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-datatype": "date" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_datatype_on_collection_elements) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/keywords",
        "items": {
          "type": "string",
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "tags": [ "a", "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/keywords": [
        { "@value": "a", "@type": "http://www.w3.org/2001/XMLSchema#token" },
        { "@value": "b", "@type": "http://www.w3.org/2001/XMLSchema#token" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_on_collection_elements) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "names": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/name",
        "items": { "type": "string", "x-jsonld-language": "fr" }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "names": [ "Jean", "Marie" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        { "@value": "Jean", "@language": "fr" },
        { "@value": "Marie", "@language": "fr" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_mixed_collection_element_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "items": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/items",
        "items": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "items": [ "a", {} ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/items/1", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/properties/items/items/x-jsonld-datatype");
}

TEST(JSONLD_reverse_to_empty_array_yields_empty_document) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "array", "x-jsonld-reverse": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-language": "en" },
          { "x-jsonld-language": "fr" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "A JSON-LD language cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-language",
      "#/properties/x/allOf/1/x-jsonld-language");
}

TEST(JSONLD_direction_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-direction": "ltr" },
          { "x-jsonld-direction": "rtl" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      "A JSON-LD direction cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-direction",
      "#/properties/x/allOf/1/x-jsonld-direction");
}

TEST(JSONLD_language_idempotent_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-language": "en" },
          { "x-jsonld-language": "en" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "hi", "@language": "en" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_array_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-datatype": [ "http://www.w3.org/2001/XMLSchema#date" ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_datatype_keyword_iri_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-datatype": "@json" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_datatype_urn_scheme_accepted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "urn:example:kind"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "v", "@type": "urn:example:kind" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_private_use_tag_accepted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "x-private"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "v", "@language": "x-private" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_root_scalar_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON("v")JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_type_on_root_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-type": "https://schema.org/Thing"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON("v")JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/x-jsonld-type");
}

TEST(JSONLD_datatype_on_root_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/x-jsonld-datatype");
}

TEST(JSONLD_json_on_null_is_a_json_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "https://schema.org/x", "x-jsonld-json": true }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": null,
          "@type": "@json"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_falsy_zero) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#int"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 0 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "0", "@type": "http://www.w3.org/2001/XMLSchema#int" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_double_positive_zero) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#double"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 0.0 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "0.0E0",
          "@type": "http://www.w3.org/2001/XMLSchema#double"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_double_negative_zero) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#double"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": -0.0 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "-0.0E0",
          "@type": "http://www.w3.org/2001/XMLSchema#double"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_anyof_datatype_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date" },
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/anyOf/0/x-jsonld-datatype",
      "#/properties/x/anyOf/1/x-jsonld-datatype");
}

TEST(JSONLD_two_reverse_predicates) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "rel": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Person",
        "allOf": [
          { "x-jsonld-reverse": "https://schema.org/a" },
          { "x-jsonld-reverse": "https://schema.org/b" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "rel": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/a": [
          { "@type": [ "https://schema.org/Person" ] }
        ],
        "https://schema.org/b": [
          { "@type": [ "https://schema.org/Person" ] }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_on_nested_array_element_flattens) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "m": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/m",
        "items": {
          "type": "array",
          "items": {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
          }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "m": [ [ "a" ], [ "b" ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/m": [
        { "@value": "a", "@type": "http://www.w3.org/2001/XMLSchema#token" },
        { "@value": "b", "@type": "http://www.w3.org/2001/XMLSchema#token" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_null_without_override_is_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-graph": null
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_object_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-json": {} } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "The value of x-jsonld-json must be a boolean",
      "#/properties/x/x-jsonld-json");
}

TEST(JSONLD_language_non_canonical_case_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-language": "en" },
          { "x-jsonld-language": "EN" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language "
      "tag",
      "#/properties/x/allOf/1/x-jsonld-language");
}

TEST(JSONLD_type_object_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": {}
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_type_array_with_number_element_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": [ "https://schema.org/A", 42 ]
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_id_empty_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-id": "" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/x/x-jsonld-id");
}

TEST(JSONLD_id_array_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-id": [ "https://schema.org/x" ] } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/x/x-jsonld-id");
}

TEST(JSONLD_id_boolean_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-id": true } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/x/x-jsonld-id");
}

TEST(JSONLD_datatype_empty_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-datatype": "" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_reverse_empty_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "object", "x-jsonld-reverse": "" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-reverse must be an absolute IRI",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_direction_number_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-direction": 5 } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      R"(The value of x-jsonld-direction must be "ltr" or "rtl")",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_json_and_graph_on_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-json": true,
        "x-jsonld-graph": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "obj": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/obj", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/obj/x-jsonld-json", "#/properties/obj/x-jsonld-graph");
}

TEST(JSONLD_datatype_dedup_via_ref_diamond) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "dated": { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date" }
    },
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "$ref": "#/$defs/dated" },
          { "$ref": "#/$defs/dated" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2024-01-01" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2024-01-01",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_variant_subtag_accepted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "de-DE-1996"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hallo" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": "hallo", "@language": "de-DE-1996" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_empty) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-graph": true
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  const auto expected{
      sourcemeta::core::parse_json(R"JSON([ { "@graph": [] } ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_leading_whitespace_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-language": " en" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_property_name_is_replaced_by_the_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "c": { "type": "string", "x-jsonld-id": "https://schema.org/color" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "c": "red" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/color": [ { "@value": "red" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_two_people_keep_their_own_birth_dates) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "people": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/member",
        "items": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Person",
          "properties": {
            "name": {
              "type": "string",
              "x-jsonld-id": "https://schema.org/name"
            },
            "dob": {
              "type": "string",
              "x-jsonld-id": "https://schema.org/birthDate",
              "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date"
            }
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({
    "people": [
      { "name": "Ada", "dob": "1815-12-10" },
      { "name": "Bob", "dob": "1990-05-15" }
    ]
  })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/member": [
        {
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Ada" } ],
          "https://schema.org/birthDate": [
            {
              "@value": "1815-12-10",
              "@type": "http://www.w3.org/2001/XMLSchema#date"
            }
          ]
        },
        {
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Bob" } ],
          "https://schema.org/birthDate": [
            {
              "@value": "1990-05-15",
              "@type": "http://www.w3.org/2001/XMLSchema#date"
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_graph_false_alone_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "object", "x-jsonld-graph": false } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_false_alone_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "object", "x-jsonld-json": false } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_non_canonical_region_case_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-language": "en-US" },
          { "x-jsonld-language": "en-us" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language "
      "tag",
      "#/properties/x/allOf/1/x-jsonld-language");
}

TEST(JSONLD_language_non_canonical_script_case_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "zh-hant-tw"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language "
      "tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_language_non_canonical_extension_case_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "en-a-BBB"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language "
      "tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_json_and_type_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-json": true,
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_reverse_to_json_literal_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-reverse": "https://schema.org/x",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_json_object_without_edge_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "object", "x-jsonld-json": true } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": 1 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_set_over_array) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/keywords",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "tags": [ "a", "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/keywords": [ { "@value": "a" }, { "@value": "b" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_over_array) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "steps": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/step",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "steps": [ 1, 2, 3 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/step": [
        {
          "@list": [ { "@value": 1 }, { "@value": 2 }, { "@value": 3 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_over_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "label": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/name",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "label": { "en": "Hello", "fr": "Bonjour" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        { "@value": "Hello", "@language": "en" },
        { "@value": "Bonjour", "@language": "fr" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_array_members) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "label": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/name",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "label": { "en": [ "Hi", "Hello" ] } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        { "@value": "Hi", "@language": "en" },
        { "@value": "Hello", "@language": "en" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_plain_values) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "data": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/data",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "data": { "a": "foo", "b": "bar" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/data": [
        { "@value": "foo", "@index": "a" },
        { "@value": "bar", "@index": "b" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_none_key) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "data": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/data",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "data": { "@none": "plain", "a": "foo" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/data": [
        { "@value": "plain" },
        { "@value": "foo", "@index": "a" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_annotated_members) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "items": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/items",
        "x-jsonld-container": "@index",
        "additionalProperties": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Item"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "items": { "x": {}, "y": {} } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/items": [
        { "@type": [ "https://schema.org/Item" ], "@index": "x" },
        { "@type": [ "https://schema.org/Item" ], "@index": "y" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_unknown_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "array", "x-jsonld-container": "@graph" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      R"(The value of x-jsonld-container must be "@list", "@set", "@language", or "@index")",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_non_string_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "array", "x-jsonld-container": 5 } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      R"(The value of x-jsonld-container must be "@list", "@set", "@language", or "@index")",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-container": "@list" },
          { "x-jsonld-container": "@set" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-container",
      "#/properties/x/allOf/1/x-jsonld-container");
}

TEST(JSONLD_container_list_on_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD list or set container can only be assigned to an array value",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_language_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language or index container can only be assigned to an object "
      "value",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_language_non_string_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": 5 } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires string or null members",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_and_type_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_container_and_datatype_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_container_with_reverse_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-reverse": "https://schema.org/x",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ {} ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_container_without_edge_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "array", "x-jsonld-container": "@list" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_empty_array) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@list": [] } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_set_empty_array_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_none_key) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "label": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/name",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "label": { "@none": "plain", "en": "Hello" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        { "@value": "plain" },
        { "@value": "Hello", "@language": "en" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_set_explicit_matches_default) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ "a" ], "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "a" }, { "@value": "b" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_in_oneof_only_matching_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "x-jsonld-id": "https://schema.org/v",
        "oneOf": [
          { "type": "array", "x-jsonld-container": "@list" },
          { "type": "object", "x-jsonld-container": "@index" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "v": [ "a", "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/v": [
        { "@list": [ { "@value": "a" }, { "@value": "b" } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_under_not_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "v": {
        "not": {
          "type": "object",
          "x-jsonld-id": "https://schema.org/bad",
          "x-jsonld-container": "@index"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "v": [ "a" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_over_array_of_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list",
        "items": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Person"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ {}, {} ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@list": [
            { "@type": [ "https://schema.org/Person" ] },
            { "@type": [ "https://schema.org/Person" ] }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_null_member_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "a": null, "b": "keep" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "keep", "@index": "b" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_on_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD list or set container can only be assigned to an array value",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_index_on_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language or index container can only be assigned to an object "
      "value",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_idempotent_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-container": "@list" },
          { "x-jsonld-container": "@list" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@list": [ { "@value": "a" } ] } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_nested_in_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "profile": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/profile",
        "x-jsonld-type": "https://schema.org/Person",
        "properties": {
          "label": {
            "type": "object",
            "x-jsonld-id": "https://schema.org/name",
            "x-jsonld-container": "@language"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "profile": { "label": { "en": "Ada" } } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/profile": [
        {
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Ada", "@language": "en" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_and_graph_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "x-jsonld-graph": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": 1 } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-graph");
}

TEST(JSONLD_container_and_json_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-json");
}

TEST(JSONLD_container_index_empty_object_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_empty_array_member_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": [] } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_null_member_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": null } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_annotated_null_member_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "properties": {
          "en": { "x-jsonld-datatype": "https://example.com/A" }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": null } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_json_null_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "properties": {
          "en": { "x-jsonld-json": true }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": null } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/en", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/properties/en/x-jsonld-json");
}

TEST(JSONLD_container_language_null_in_array_member_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "label": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/name",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "label": { "en": [ "Hi", null ] } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [
        { "@value": "Hi", "@language": "en" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_at_root_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "x-jsonld-container": "@list"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON([ "a", "b" ])JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_nested_arrays_nest) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ "a" ], "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@list": [
            { "@list": [ { "@value": "a" } ] },
            { "@value": "b" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_invalid_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "not a tag": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/x",
                                  sourcemeta::blaze::JSONLDFacet::Container,
                                  "A JSON-LD language container requires "
                                  "canonical BCP 47 language tag keys",
                                  "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_set_of_lists) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "items": { "type": "array", "x-jsonld-container": "@list" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ 1, 2 ], [ 3 ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@list": [ { "@value": 1 }, { "@value": 2 } ] },
        { "@list": [ { "@value": 3 } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_array_member_flattens) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "a": [ 1, 2 ], "b": "c" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": 1, "@index": "a" },
        { "@value": 2, "@index": "a" },
        { "@value": "c", "@index": "b" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_undescribed_object_member_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": { "k": 1 } } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_edge_on_index_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "additionalProperties": { "x-jsonld-id": "https://schema.org/inner" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/a", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to a container member",
      "#/properties/x/additionalProperties/x-jsonld-id",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_edge_on_language_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "additionalProperties": { "x-jsonld-id": "https://schema.org/inner" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/en", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/additionalProperties/x-jsonld-id");
}

TEST(JSONLD_container_language_non_canonical_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "EN": "hi" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires canonical BCP 47 language tag "
      "keys",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_language_empty_string_member) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "", "@language": "en" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_key_not_validated) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "!weird key!": "v" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "v", "@index": "!weird key!" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_of_index_nested) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "additionalProperties": {
          "type": "object",
          "x-jsonld-container": "@index"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "a": { "b": "v" } } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "v", "@index": "b" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_with_null_element) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1, null, 2 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@list": [ { "@value": 1 }, { "@value": 2 } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_array_with_nonstring_member_is_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": [ "a", 5 ] } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires string or null members",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_language_nested_array_member_is_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "en": [ [ "a" ] ] } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires string or null members",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_uppercase_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "type": "array", "x-jsonld-container": "@LIST" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      R"(The value of x-jsonld-container must be "@list", "@set", "@language", or "@index")",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_language_with_reverse_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-reverse": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_container_language_complex_tag_key) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "zh-Hant-HK": "y" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": "y", "@language": "zh-Hant-HK" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_conflict_via_anyof_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          { "x-jsonld-container": "@list" },
          { "x-jsonld-container": "@set" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container cannot be assigned more than one value",
      "#/properties/x/anyOf/0/x-jsonld-container",
      "#/properties/x/anyOf/1/x-jsonld-container");
}

TEST(JSONLD_container_set_with_null_element) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1, null ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": 1 } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_boolean_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "array", "x-jsonld-container": true } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      R"(The value of x-jsonld-container must be "@list", "@set", "@language", or "@index")",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_empty_string_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "array", "x-jsonld-container": "" } }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      R"(The value of x-jsonld-container must be "@list", "@set", "@language", or "@index")",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_list_of_nested_arrays_nest) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ 1 ], [ 2 ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@list": [
            { "@list": [ { "@value": 1 } ] },
            { "@list": [ { "@value": 2 } ] }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_scalar_member_with_type_is_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "additionalProperties": { "x-jsonld-type": "https://schema.org/Foo" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x/a", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/x/additionalProperties/x-jsonld-type");
}

TEST(JSONLD_container_language_numeric_key_is_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "123": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/x",
                                  sourcemeta::blaze::JSONLDFacet::Container,
                                  "A JSON-LD language container requires "
                                  "canonical BCP 47 language tag keys",
                                  "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_language_object_member_is_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": {} } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires string or null members",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_container_set_single_nested_array_flattens) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ "a" ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "a" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_index_recursive_ref_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "node": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Node",
        "properties": {
          "kids": {
            "type": "object",
            "x-jsonld-id": "https://schema.org/child",
            "x-jsonld-container": "@index",
            "additionalProperties": { "$ref": "#/$defs/node" }
          }
        }
      }
    },
    "$ref": "#/$defs/node"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "kids": { "a": {}, "b": {} } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Node" ],
      "https://schema.org/child": [
        { "@type": [ "https://schema.org/Node" ], "@index": "a" },
        { "@type": [ "https://schema.org/Node" ], "@index": "b" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_list_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_language_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_container_set_over_array_of_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "items": {
          "type": "object",
          "x-jsonld-type": "https://schema.org/Person"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ {}, {} ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@type": [ "https://schema.org/Person" ] },
        { "@type": [ "https://schema.org/Person" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_object_id_from_member) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Book",
    "x-jsonld-self": "urn:isbn:{isbn}",
    "properties": {
      "isbn": { "type": "string", "x-jsonld-id": "https://schema.org/isbn" }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "isbn": "978-0131103627" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@id": "urn:isbn:978-0131103627",
      "@type": [ "https://schema.org/Book" ],
      "https://schema.org/isbn": [ { "@value": "978-0131103627" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_object_id_from_multiple_members) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-self": "https://example.com/{country}/{city}",
    "properties": {
      "country": { "type": "string" },
      "city": { "type": "string" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "country": "us", "city": "nyc" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@id": "https://example.com/us/nyc" }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_scalar_reference_entity_model) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/priceCurrency",
        "x-jsonld-type": "https://schema.org/Currency",
        "x-jsonld-self": "https://www.iso.org/iso-4217/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/priceCurrency": [
        {
          "@id": "https://www.iso.org/iso-4217/USD",
          "@type": [ "https://schema.org/Currency" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_scalar_reference_without_type) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "seeAlso": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/sameAs",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "seeAlso": "https://other.example.com/x" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/sameAs": [
        { "@id": "https://other.example.com/x" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_scalar_reference_multiple_types) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/priceCurrency",
        "x-jsonld-type": [
          "https://schema.org/Currency",
          "https://schema.org/Thing"
        ],
        "x-jsonld-self": "https://www.iso.org/iso-4217/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "EUR" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/priceCurrency": [
        {
          "@id": "https://www.iso.org/iso-4217/EUR",
          "@type": [
            "https://schema.org/Currency",
            "https://schema.org/Thing"
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reserved_expansion_verbatim_iri) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "homepage": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/url",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "homepage": "https://ada.example.com/" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        { "@id": "https://ada.example.com/" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_simple_expansion_percent_encodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "code": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "code": "a/b" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/identifier": [
        { "@id": "https://example.com/a%2Fb" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_object_member_reserved_expansion) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/relatedLink",
        "x-jsonld-self": "{+url}",
        "properties": { "url": { "type": "string" } }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "link": { "url": "https://other.example.com/page" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/relatedLink": [
        { "@id": "https://other.example.com/page" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_root_object_id) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-self": "https://example.com/things/{id}",
    "properties": {
      "id": { "type": "string" },
      "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "id": "42", "name": "Thing" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@id": "https://example.com/things/42",
      "https://schema.org/name": [ { "@value": "Thing" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_root_scalar_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-type": "https://schema.org/Currency",
    "x-jsonld-self": "https://www.iso.org/iso-4217/{this}"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON("USD")JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@id": "https://www.iso.org/iso-4217/USD",
      "@type": [ "https://schema.org/Currency" ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_data_driven_type_pattern) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "kind": {
        "type": "string",
        "x-jsonld-id": "http://www.w3.org/1999/02/22-rdf-syntax-ns#type",
        "x-jsonld-self": "https://schema.org/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "kind": "Book" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "http://www.w3.org/1999/02/22-rdf-syntax-ns#type": [
        { "@id": "https://schema.org/Book" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reverse_edge_to_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "series": {
        "type": "string",
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "series": "https://example.com/series/1" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/hasPart": [
          { "@id": "https://example.com/series/1" }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reverse_edge_to_array_of_references) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "parts": {
        "type": "array",
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "items": { "type": "string", "x-jsonld-self": "{+this}" }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "parts": [ "https://example.com/1", "https://example.com/2" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/hasPart": [
          { "@id": "https://example.com/1" },
          { "@id": "https://example.com/2" }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reverse_edge_to_mixed_array_of_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "parts": {
        "type": "array",
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "items": {
          "anyOf": [
            { "type": "object", "x-jsonld-type": "https://schema.org/Person" },
            { "type": "string", "x-jsonld-self": "{+this}" }
          ]
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "parts": [ {}, "https://example.com/1" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/hasPart": [
          { "@type": [ "https://schema.org/Person" ] },
          { "@id": "https://example.com/1" }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reverse_to_array_with_literal_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "parts": {
        "type": "array",
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "items": {
          "anyOf": [
            { "type": "object", "x-jsonld-type": "https://schema.org/Person" },
            { "type": "string" }
          ]
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "parts": [ {}, "plain" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/parts", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/parts/x-jsonld-reverse");
}

TEST(JSONLD_self_idempotent_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "homepage": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/url",
        "allOf": [
          { "x-jsonld-self": "{+this}" },
          { "x-jsonld-self": "{+this}" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "homepage": "https://ada.example.com/" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        { "@id": "https://ada.example.com/" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_object_with_graph) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-self": "https://example.com/graphs/{id}",
    "x-jsonld-graph": true,
    "properties": {
      "id": { "type": "string" },
      "title": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "id": "g1", "title": "My Graph" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@id": "https://example.com/graphs/g1",
      "@graph": [
        {
          "@id": "https://example.com/graphs/g1",
          "https://schema.org/name": [ { "@value": "My Graph" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_via_ref_composition) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "author": {
        "$ref": "#/$defs/person",
        "x-jsonld-id": "https://schema.org/author"
      }
    },
    "$defs": {
      "person": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Person",
        "x-jsonld-self": "https://example.com/people/{id}",
        "properties": {
          "id": { "type": "string" },
          "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "author": { "id": "ada", "name": "Ada" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/author": [
        {
          "@id": "https://example.com/people/ada",
          "@type": [ "https://schema.org/Person" ],
          "https://schema.org/name": [ { "@value": "Ada" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_constant_template) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "config": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/config",
        "x-jsonld-self": "https://example.com/singleton"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "config": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/config": [
        { "@id": "https://example.com/singleton" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_array_of_scalar_references) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currencies": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/currency",
        "items": {
          "type": "string",
          "x-jsonld-type": "https://schema.org/Currency",
          "x-jsonld-self": "https://www.iso.org/iso-4217/{this}"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "currencies": [ "USD", "EUR" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/currency": [
        {
          "@id": "https://www.iso.org/iso-4217/USD",
          "@type": [ "https://schema.org/Currency" ]
        },
        {
          "@id": "https://www.iso.org/iso-4217/EUR",
          "@type": [ "https://schema.org/Currency" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_array_of_object_ids) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "people": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/knows",
        "items": {
          "type": "object",
          "x-jsonld-self": "https://example.com/people/{id}",
          "properties": { "id": { "type": "string" } }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "people": [ { "id": "ada" }, { "id": "bob" } ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/knows": [
        { "@id": "https://example.com/people/ada" },
        { "@id": "https://example.com/people/bob" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_scalar_without_edge_is_standalone) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "ref": { "type": "string", "x-jsonld-self": "{+this}" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "ref": "https://example.com/x" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@id": "https://example.com/x" }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_absent_property_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/priceCurrency",
        "x-jsonld-self": "https://www.iso.org/iso-4217/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "other": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_non_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-self": 42 } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "The value of x-jsonld-self must be a URI Template",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_invalid_template_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "x-jsonld-self": "https://example.com/{" } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "The value of x-jsonld-self must be a URI Template",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_unbound_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "obj": { "other": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/obj",
                                  sourcemeta::blaze::JSONLDFacet::Self,
                                  "A JSON-LD self identity template variable "
                                  "must bind to an instance value",
                                  "#/properties/obj/x-jsonld-self");
}

TEST(JSONLD_self_empty_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "obj": { "id": "" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/obj", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable cannot bind to an empty "
      "string",
      "#/properties/obj/x-jsonld-self");
}

TEST(JSONLD_self_unbound_scalar_variable_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{foo}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/x",
                                  sourcemeta::blaze::JSONLDFacet::Self,
                                  "A JSON-LD self identity template variable "
                                  "must bind to an instance value",
                                  "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_object_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "obj": { "id": {} } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/obj",
                                  sourcemeta::blaze::JSONLDFacet::Self,
                                  "A JSON-LD self identity template variable "
                                  "can only bind to a string value",
                                  "#/properties/obj/x-jsonld-self");
}

TEST(JSONLD_self_array_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "obj": { "id": [ 1 ] } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/obj",
                                  sourcemeta::blaze::JSONLDFacet::Self,
                                  "A JSON-LD self identity template variable "
                                  "can only bind to a string value",
                                  "#/properties/obj/x-jsonld-self");
}

TEST(JSONLD_self_non_iri_expansion_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity must expand to an absolute IRI",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_template_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_null_member_binding_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "obj": { "id": null } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/obj",
                                  sourcemeta::blaze::JSONLDFacet::Self,
                                  "A JSON-LD self identity template variable "
                                  "cannot bind to a null value",
                                  "#/properties/obj/x-jsonld-self");
}

TEST(JSONLD_self_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-self": "https://example.com/a/{this}" },
          { "x-jsonld-self": "https://example.com/b/{this}" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-self",
      "#/properties/x/allOf/1/x-jsonld-self");
}

TEST(JSONLD_self_and_datatype_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/y" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot carry a datatype, language, or "
      "direction",
      "#/properties/x/x-jsonld-self", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_self_and_language_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "en",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/y" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot carry a datatype, language, or "
      "direction",
      "#/properties/x/x-jsonld-self", "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_self_and_direction_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-direction": "ltr",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/y" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot carry a datatype, language, or "
      "direction",
      "#/properties/x/x-jsonld-self", "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_self_and_container_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_and_json_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/y" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity can only be assigned to an object or scalar "
      "value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_in_oneof_only_matching_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "value": {
        "x-jsonld-id": "https://schema.org/identifier",
        "oneOf": [
          {
            "type": "string",
            "x-jsonld-self": "https://example.com/strings/{this}"
          },
          { "type": "number" }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "value": "abc" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/identifier": [
        { "@id": "https://example.com/strings/abc" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_under_not_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "not": {
          "type": "number",
          "x-jsonld-self": "https://example.com/{this}"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/y" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "https://example.com/y" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_prefix_modifier_truncates) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this:3}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "USDXXX" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/USD" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_multiple_variables_in_expression) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-self": "https://example.com/{country,city}",
    "properties": {
      "country": { "type": "string" },
      "city": { "type": "string" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "country": "us", "city": "nyc" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@id": "https://example.com/us,nyc" }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_query_expansion_produces_iri) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/thing{?this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/thing?this=USD" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_unicode_value_stays_raw) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "café" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/café" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reserved_expansion_unicode_iri_stays_raw) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/café" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/café" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reserved_expansion_keeps_percent_triplets) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "{+this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/caf%C3%A9" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/caf%C3%A9" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_simple_expansion_encodes_percent_sign) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "caf%C3%A9" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/caf%25C3%25A9" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_index_container_object_members) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "additionalProperties": {
          "type": "object",
          "x-jsonld-self": "https://example.com/{id}",
          "properties": { "id": { "type": "string" } }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "k1": { "id": "a" }, "k2": { "id": "b" } } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/a", "@index": "k1" },
        { "@id": "https://example.com/b", "@index": "k2" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_index_container_scalar_members) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "additionalProperties": {
          "type": "string",
          "x-jsonld-self": "https://example.com/{this}"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": { "k1": "a", "k2": "b" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/a", "@index": "k1" },
        { "@id": "https://example.com/b", "@index": "k2" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_reverse_edge_to_object_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "x-jsonld-self": "https://example.com/{id}",
        "properties": { "id": { "type": "string" } }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "id": "p1" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/hasPart": [
          { "@id": "https://example.com/p1" }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_root_scalar_reference_without_type) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-self": "{+this}"
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON("https://example.com/thing")JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@id": "https://example.com/thing" }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_ref_diamond_binds_each_location) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a": {
        "$ref": "#/$defs/link",
        "x-jsonld-id": "https://schema.org/a"
      },
      "b": {
        "$ref": "#/$defs/link",
        "x-jsonld-id": "https://schema.org/b"
      }
    },
    "$defs": {
      "link": { "type": "string", "x-jsonld-self": "{+this}" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "a": "https://example.com/1", "b": "https://example.com/2" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [ { "@id": "https://example.com/1" } ],
      "https://schema.org/b": [ { "@id": "https://example.com/2" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_constant_on_null_value_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/fixed"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_numeric_scalar_binding_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "integer",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 42 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable can only bind to a string "
      "value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_numeric_member_binding_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "obj": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/o",
        "x-jsonld-self": "https://example.com/{id}",
        "properties": { "id": { "type": "integer" } }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "obj": { "id": 42 } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/obj", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable can only bind to a string "
      "value",
      "#/properties/obj/x-jsonld-self");
}

TEST(JSONLD_self_boolean_scalar_binding_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": true })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable can only bind to a string "
      "value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_empty_template_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": ""
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity must expand to an absolute IRI",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_blank_node_expansion_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "_:{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "b0" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity must expand to an absolute IRI",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_array_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "x": { "type": "string", "x-jsonld-self": [ "a" ] } }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "The value of x-jsonld-self must be a URI Template",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_self_on_language_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "additionalProperties": {
          "type": "string",
          "x-jsonld-self": "https://example.com/{this}"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "hello" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/en", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/additionalProperties/x-jsonld-self");
}

TEST(JSONLD_datatype_on_language_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "additionalProperties": {
          "type": "string",
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "hello" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/en", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/additionalProperties/x-jsonld-datatype");
}

TEST(JSONLD_direction_on_language_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "additionalProperties": {
          "type": "string",
          "x-jsonld-direction": "rtl"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "ar": "hello" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/ar", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/additionalProperties/x-jsonld-direction");
}

TEST(JSONLD_self_scalar_multi_predicate_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-self": "{+this}",
        "allOf": [
          { "x-jsonld-id": "https://schema.org/a" },
          { "x-jsonld-id": "https://schema.org/b" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "https://example.com/1" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [ { "@id": "https://example.com/1" } ],
      "https://schema.org/b": [ { "@id": "https://example.com/1" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_edge_on_root_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-id": "https://schema.org/x",
    "x-jsonld-self": "{+this}"
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON("https://example.com/x")JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to the document root",
      "#/x-jsonld-id");
}

TEST(JSONLD_self_mailto_scalar_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:user@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_scalar_reference_with_type) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-type": "https://schema.org/ContactPoint",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        {
          "@id": "mailto:user@example.com",
          "@type": [ "https://schema.org/ContactPoint" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_encodes_reserved_characters) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "gorby%kremvax@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:gorby%25kremvax@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_encodes_fragment_delimiter) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "a#b@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:a%23b@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_lowercases_domain) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "User@EXAMPLE.COM" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:User@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_punycode_domain_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@xn--bcher-kva.example" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:user@xn--bcher-kva.example" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_quoted_local_part) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "\"a b\"@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:%22a%20b%22@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_address_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@[192.168.1.1]" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:user@%5B192.168.1.1%5D" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_root_scalar_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-type": "https://schema.org/ContactPoint",
    "x-jsonld-self": "mailto"
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON("user@example.com")JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@id": "mailto:user@example.com",
      "@type": [ "https://schema.org/ContactPoint" ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_reverse_edge_to_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-reverse": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/email": [
          { "@id": "mailto:user@example.com" }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_fuses_with_value_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        {
          "@id": "mailto:user@example.com",
          "https://example.com/carries": [ { "@value": "user@example.com" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_with_constants) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto",
        "x-jsonld-constants": {
          "https://example.com/status": "verified"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        {
          "@id": "mailto:user@example.com",
          "https://example.com/status": [ { "@value": "verified" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_idempotent_via_allof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "allOf": [
          { "x-jsonld-self": "mailto" },
          { "x-jsonld-self": "mailto" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:user@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "email": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_invalid_address_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "email": "plain" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_empty_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "email": "" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_internationalized_address_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "usér@example.com" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_internationalized_domain_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@bücher.example" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_fully_internationalized_address_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "실례@실례.테스트" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_non_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "email": 42 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity scheme can only be assigned to a string value",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_on_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": { "address": "user@example.com" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity scheme can only be assigned to a string value",
      "#/properties/email/x-jsonld-self");
}

TEST(JSONLD_self_mailto_conflict_with_template_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "allOf": [
          { "x-jsonld-self": "mailto" },
          { "x-jsonld-self": "https://example.com/{this}" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/email", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot be assigned more than one value",
      "#/properties/email/allOf/0/x-jsonld-self",
      "#/properties/email/allOf/1/x-jsonld-self");
}

TEST(JSONLD_self_acct_scalar_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "alice@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/identifier": [
        { "@id": "acct:alice@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_acct_encodes_at_sign_in_user_part) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "juliet@capulet.example@shoppingsite.example" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/identifier": [
        { "@id": "acct:juliet%40capulet.example@shoppingsite.example" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_acct_punycode_host_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "alice@xn--bcher-kva.example" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/identifier": [
        { "@id": "acct:alice@xn--bcher-kva.example" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_acct_lowercases_host) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "Alice@Example.COM" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/identifier": [
        { "@id": "acct:Alice@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_acct_missing_host_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "account": "alice" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/account", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/account/x-jsonld-self");
}

TEST(JSONLD_self_acct_invalid_host_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "alice@-example-" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/account", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/account/x-jsonld-self");
}

TEST(JSONLD_self_acct_internationalized_user_part_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "alíce@example.com" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/account", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/account/x-jsonld-self");
}

TEST(JSONLD_self_acct_internationalized_host_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "account": "alice@bücher.example" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/account", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity value is outside the domain of its scheme",
      "#/properties/account/x-jsonld-self");
}

TEST(JSONLD_self_acct_non_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "account": {
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "acct"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "account": true })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/account", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity scheme can only be assigned to a string value",
      "#/properties/account/x-jsonld-self");
}

TEST(JSONLD_self_unknown_scheme_name_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "document": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/identifier",
        "x-jsonld-self": "doi"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "document": "10.1000/182" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/document", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity must expand to an absolute IRI",
      "#/properties/document/x-jsonld-self");
}

TEST(JSONLD_self_mailto_prefixed_template_keeps_template_treatment) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto:{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:user%40example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_override_specializes_referenced_template) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": "mailto",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "https://example.com/theirs/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/email": [
        { "@id": "mailto:user@example.com" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_self_mailto_override_tombstone_restores_plain_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "email": {
        "x-jsonld-id": "https://schema.org/email",
        "x-jsonld-self": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "mailto"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "email": "user@example.com" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/email": [ { "@value": "user@example.com" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_specializes_referenced_datatype) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "recordedAt": {
        "x-jsonld-id": "https://schema.org/dateCreated",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "recordedAt": "2026-01-15T10:00:00Z" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/dateCreated": [
        {
          "@value": "2026-01-15T10:00:00Z",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTimeStamp"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_specializes_referenced_datatype_with_embedded_resource) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/consumer",
    "type": "object",
    "properties": {
      "recordedAt": {
        "x-jsonld-id": "https://schema.org/dateCreated",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
        "x-jsonld-override": true,
        "$ref": "https://example.com/library"
      }
    },
    "$defs": {
      "library": {
        "$id": "https://example.com/library",
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "recordedAt": "2026-01-15T10:00:00Z" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/dateCreated": [
        {
          "@value": "2026-01-15T10:00:00Z",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTimeStamp"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_flag_on_referenced_schema_cannot_shadow_upward) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "recordedAt": {
        "x-jsonld-id": "https://schema.org/dateCreated",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime",
        "x-jsonld-override": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "recordedAt": "2026-01-15T10:00:00Z" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/recordedAt", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/library/x-jsonld-datatype",
      "#/properties/recordedAt/x-jsonld-datatype",
      "#/$defs/library/x-jsonld-override");
}

TEST(JSONLD_override_flag_beats_flagged_referenced_schema) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "recordedAt": {
        "x-jsonld-id": "https://schema.org/dateCreated",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime",
        "x-jsonld-override": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "recordedAt": "2026-01-15T10:00:00Z" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/dateCreated": [
        {
          "@value": "2026-01-15T10:00:00Z",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTimeStamp"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_midlayer_specializes_base) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/middle"
      }
    },
    "$defs": {
      "middle": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/base"
      },
      "base": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_beats_midlayer_and_base) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString",
        "x-jsonld-override": true,
        "$ref": "#/$defs/middle"
      }
    },
    "$defs": {
      "middle": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/base"
      },
      "base": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#normalizedString"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(
    JSONLD_override_outer_plain_value_with_flagged_midlayer_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString",
        "$ref": "#/$defs/middle"
      }
    },
    "$defs": {
      "middle": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/base"
      },
      "base": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/middle/x-jsonld-datatype", "#/properties/x/x-jsonld-datatype",
      "#/$defs/middle/x-jsonld-override");
}

TEST(JSONLD_override_heals_conflicting_references) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString",
        "x-jsonld-override": true,
        "allOf": [
          { "$ref": "#/$defs/first" },
          { "$ref": "#/$defs/second" }
        ]
      }
    },
    "$defs": {
      "first": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      },
      "second": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#normalizedString"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_heals_conflicting_references_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString",
        "x-jsonld-override": true,
        "allOf": [
          { "$ref": "#/$defs/second" },
          { "$ref": "#/$defs/first" }
        ]
      }
    },
    "$defs": {
      "first": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      },
      "second": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#normalizedString"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_sibling_branch_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string",
            "x-jsonld-override": true
          },
          {
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype",
      "#/properties/x/allOf/0/x-jsonld-override");
}

TEST(JSONLD_override_identical_values_dedupe) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#string"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_without_sibling_annotations_is_a_no_op) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#string"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_false_does_not_shadow) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": false,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/library/x-jsonld-datatype", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_override_false_does_not_license_tombstones) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": null,
        "x-jsonld-override": false,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#string"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_false_with_identical_value_dedupes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string",
        "x-jsonld-override": false,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#string"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_false_json_false_stays_a_no_op) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": false,
        "x-jsonld-override": false,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": 1 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": { "a": 1 }, "@type": "@json" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_non_boolean_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-override": "yes"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Override,
      "The value of x-jsonld-override must be a boolean",
      "#/properties/x/x-jsonld-override");
}

TEST(JSONLD_override_datatype_tombstone_yields_plain_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "hi" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_datatype_null_without_override_is_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": null
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_beats_midlayer_tombstone) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/middle"
      }
    },
    "$defs": {
      "middle": {
        "x-jsonld-datatype": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/base"
      },
      "base": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_midlayer_tombstone_removes_base_datatype) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/middle"
      }
    },
    "$defs": {
      "middle": {
        "x-jsonld-datatype": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/base"
      },
      "base": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "hi" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_language_tombstone_yields_untagged_string) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "hi" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_direction_tombstone_keeps_language) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-direction": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-language": "ar",
        "x-jsonld-direction": "rtl"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "مرحبا" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "مرحبا", "@language": "ar" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_language_spelling_prefers_winner) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "en-US",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-language": "en-GB"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "hi", "@language": "en-US" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_container_tombstone_restores_default_collection) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "array",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a", "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "a" },
        { "@value": "b" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_specializes_referenced_container) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "array",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a", "b" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "a" },
        { "@value": "b" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_specializes_referenced_self) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/mine/{this}",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "https://example.com/theirs/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@id": "https://example.com/mine/USD" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_self_tombstone_restores_plain_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "https://example.com/theirs/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ { "@value": "USD" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_datatype_with_inherited_self_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "https://example.com/theirs/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "USD" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot carry a datatype, language, or "
      "direction",
      "#/$defs/library/x-jsonld-self", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_override_datatype_with_self_tombstone_yields_typed_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string",
        "x-jsonld-self": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "https://example.com/theirs/{this}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "USD",
          "@type": "http://www.w3.org/2001/XMLSchema#string"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_self_and_type_tombstones_yield_plain_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/priceCurrency",
        "x-jsonld-self": null,
        "x-jsonld-type": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-self": "http://publications.europa.eu/resource/authority/currency/{this}",
        "x-jsonld-type": "http://publications.europa.eu/ontology/euvoc#Currency"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "EUR" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/priceCurrency": [ { "@value": "EUR" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_flag_inert_for_predicates) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/a",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/b"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [ { "@value": "hi" } ],
      "https://schema.org/b": [ { "@value": "hi" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_id_tombstone_removes_referenced_predicates) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Thing",
    "properties": {
      "x": {
        "x-jsonld-id": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "@type": [ "https://schema.org/Thing" ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_id_null_without_override_is_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": null
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_id_tombstone_coarse_replace) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "allOf": [
          {
            "x-jsonld-id": null,
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "x-jsonld-id": "https://schema.org/mine"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-id": "https://schema.org/theirs"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/mine": [ { "@value": "hi" } ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_type_tombstone_subtree_limited) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-type": null,
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "x-jsonld-type": "https://schema.org/Mine"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-type": "https://schema.org/Theirs"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@type": [ "https://schema.org/Mine" ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_reverse_tombstone_removes_referenced_reverse) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-reverse": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-reverse": "https://schema.org/parentOf"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ {} ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_json_false_is_inert_against_referenced_json_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": false,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library",
        "properties": {
          "a": {
            "x-jsonld-id": "https://schema.org/a"
          }
        }
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": 1 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": { "a": 1 },
          "@type": "@json"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_json_null_unwraps_referenced_json_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": 1 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    { "https://schema.org/x": [ {} ] }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_json_plain_false_with_referenced_true_stays_opaque) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": false,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": 1 } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": { "a": 1 }, "@type": "@json" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_json_false_sibling_true_stays_opaque) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-json": false,
            "x-jsonld-override": true
          },
          {
            "x-jsonld-json": true
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": {},
          "@type": "@json"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_graph_false_is_inert_against_referenced_graph) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-graph": false,
    "x-jsonld-override": true,
    "$ref": "#/$defs/library",
    "properties": {
      "member": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/member",
        "x-jsonld-type": "https://schema.org/Person"
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-graph": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "member": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@graph": [
        {
          "https://schema.org/member": [
            {
              "@type": [ "https://schema.org/Person" ]
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_diamond_flagged_values_dedupe) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "$ref": "#/$defs/wrapper" },
          { "$ref": "#/$defs/wrapper" }
        ]
      }
    },
    "$defs": {
      "wrapper": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/base"
      },
      "base": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_conditional_nested_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "if": { "pattern": "^2" },
        "then": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        },
        "else": { "$ref": "#/$defs/library" }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "2026-01-15T10:00:00Z" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2026-01-15T10:00:00Z",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTimeStamp"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_conditional_nested_reference_else_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "if": { "pattern": "^2" },
        "then": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        },
        "else": { "$ref": "#/$defs/library" }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "later" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "later",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTime"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_conditional_sibling_reference_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/library",
        "if": { "pattern": "^2" },
        "then": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
          "x-jsonld-override": true
        }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "x": "2026-01-15T10:00:00Z" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/library/x-jsonld-datatype",
      "#/properties/x/then/x-jsonld-datatype",
      "#/properties/x/then/x-jsonld-override");
}

TEST(JSONLD_override_conditional_sibling_reference_else_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/library",
        "if": { "pattern": "^2" },
        "then": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
          "x-jsonld-override": true
        }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "later" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "later",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTime"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dynamic_extension_point_shadows_consumer_anchor) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "extension": {
        "$dynamicAnchor": "extension",
        "x-jsonld-datatype": "https://example.com/consumer"
      },
      "library": {
        "$id": "https://example.com/library",
        "type": "string",
        "x-jsonld-datatype": "https://example.com/library",
        "x-jsonld-override": true,
        "$dynamicRef": "#extension",
        "$defs": {
          "default": { "$dynamicAnchor": "extension" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "hi", "@type": "https://example.com/library" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_dynamic_extension_point_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "extension": {
        "$dynamicAnchor": "extension",
        "x-jsonld-datatype": "https://example.com/consumer"
      },
      "library": {
        "$id": "https://example.com/library",
        "type": "string",
        "x-jsonld-datatype": "https://example.com/library",
        "$dynamicRef": "#extension",
        "$defs": {
          "default": { "$dynamicAnchor": "extension" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/extension/x-jsonld-datatype",
      "https://example.com/library#/x-jsonld-datatype");
}

TEST(JSONLD_override_outer_flag_beats_dynamic_extension_owner) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "https://example.com/outer",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "extension": {
        "$dynamicAnchor": "extension",
        "x-jsonld-datatype": "https://example.com/consumer"
      },
      "library": {
        "$id": "https://example.com/library",
        "type": "string",
        "x-jsonld-datatype": "https://example.com/library",
        "x-jsonld-override": true,
        "$dynamicRef": "#extension",
        "$defs": {
          "default": { "$dynamicAnchor": "extension" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "hi", "@type": "https://example.com/outer" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_sibling_flag_cannot_beat_dynamic_extension_owner) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "$ref": "#/$defs/library" },
          {
            "x-jsonld-datatype": "https://example.com/consumer",
            "x-jsonld-override": true
          }
        ]
      }
    },
    "$defs": {
      "extension": {
        "$dynamicAnchor": "extension"
      },
      "library": {
        "$id": "https://example.com/library",
        "type": "string",
        "x-jsonld-datatype": "https://example.com/library",
        "x-jsonld-override": true,
        "$dynamicRef": "#extension",
        "$defs": {
          "default": { "$dynamicAnchor": "extension" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "https://example.com/library#/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype",
      "https://example.com/library#/x-jsonld-override");
}

TEST(JSONLD_dynamic_extension_point_agreeing_values_dedupe) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "extension": {
        "$dynamicAnchor": "extension",
        "x-jsonld-datatype": "https://example.com/shared"
      },
      "library": {
        "$id": "https://example.com/library",
        "type": "string",
        "x-jsonld-datatype": "https://example.com/shared",
        "$dynamicRef": "#extension",
        "$defs": {
          "default": { "$dynamicAnchor": "extension" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": "hi", "@type": "https://example.com/shared" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_language_container_tombstone_reactivates_members) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/library",
        "properties": {
          "en": {
            "x-jsonld-id": "https://schema.org/en"
          }
        }
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "hi" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "https://schema.org/en": [ { "@value": "hi" } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_outer_list_tombstone_keeps_inner_lists) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": null,
        "x-jsonld-override": true,
        "$ref": "#/$defs/matrix"
      }
    },
    "$defs": {
      "matrix": {
        "type": "array",
        "x-jsonld-container": "@list",
        "items": { "$ref": "#/$defs/row" }
      },
      "row": {
        "type": "array",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ [ "a" ], [ "b" ] ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@list": [ { "@value": "a" } ] },
        { "@list": [ { "@value": "b" } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_recursive_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "value": {
        "x-jsonld-id": "https://schema.org/value",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/leaf"
      },
      "child": {
        "x-jsonld-id": "https://schema.org/child",
        "$ref": "#"
      }
    },
    "$defs": {
      "leaf": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#string"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "value": "a", "child": { "value": "b" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/child": [
        {
          "https://schema.org/value": [
            {
              "@value": "b",
              "@type": "http://www.w3.org/2001/XMLSchema#token"
            }
          ]
        }
      ],
      "https://schema.org/value": [
        {
          "@value": "a",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_mark_shadows_nothing) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal",
            "x-jsonld-override": true
          },
          { "$ref": "#/$defs/library" }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hello",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_mark_shadows_nothing_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          { "$ref": "#/$defs/library" },
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal",
            "x-jsonld-override": true
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hello",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_mark_shadows_nothing_oneof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "oneOf": [
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal",
            "x-jsonld-override": true
          },
          { "$ref": "#/$defs/library" }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hello",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_mark_shadows_nothing_oneof_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "oneOf": [
          { "$ref": "#/$defs/library" },
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal",
            "x-jsonld-override": true
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hello",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_tombstone_removes_nothing) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          {
            "type": "number",
            "x-jsonld-type": null,
            "x-jsonld-override": true
          },
          { "$ref": "#/$defs/library" }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@type": [ "https://schema.org/Thing" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_tombstone_removes_nothing_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          { "$ref": "#/$defs/library" },
          {
            "type": "number",
            "x-jsonld-type": null,
            "x-jsonld-override": true
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@type": [ "https://schema.org/Thing" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_tombstone_removes_nothing_oneof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "oneOf": [
          {
            "type": "number",
            "x-jsonld-type": null,
            "x-jsonld-override": true
          },
          { "$ref": "#/$defs/library" }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@type": [ "https://schema.org/Thing" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_dropped_tombstone_removes_nothing_oneof_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "oneOf": [
          { "$ref": "#/$defs/library" },
          {
            "type": "number",
            "x-jsonld-type": null,
            "x-jsonld-override": true
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@type": [ "https://schema.org/Thing" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_surviving_mark_beside_failed_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2026-01-15" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2026-01-15",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_surviving_mark_beside_failed_branch_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
          },
          {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2026-01-15" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2026-01-15",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_surviving_mark_beside_failed_branch_oneof) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "oneOf": [
          {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2026-01-15" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2026-01-15",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_surviving_mark_beside_failed_branch_oneof_reordered) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "oneOf": [
          {
            "type": "number",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
          },
          {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "2026-01-15" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2026-01-15",
          "@type": "http://www.w3.org/2001/XMLSchema#date"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_contains_matching_elements_only) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "values": {
        "x-jsonld-id": "https://schema.org/value",
        "type": "array",
        "contains": {
          "type": "string",
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        }
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "values": [ "ab", 7 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/value": [
        {
          "@value": "ab",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        },
        {
          "@value": 7
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_under_passing_not_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "not": {
          "type": "number",
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal",
          "x-jsonld-language": null,
          "x-jsonld-override": true
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_passing_if_shadows_through_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "if": {
          "minLength": 1,
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        },
        "else": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
        }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_failing_if_leaves_else_clean) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "if": {
          "minLength": 1,
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        },
        "else": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
        }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "5",
          "@type": "http://www.w3.org/2001/XMLSchema#decimal"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_specializes_referenced_datatype_unevaluated) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "unevaluatedProperties": false,
    "properties": {
      "recordedAt": {
        "x-jsonld-id": "https://schema.org/dateCreated",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "recordedAt": "2026-01-15T10:00:00Z" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/dateCreated": [
        {
          "@value": "2026-01-15T10:00:00Z",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTimeStamp"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_anyof_branches_share_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "type": "number",
            "$ref": "#/$defs/library"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_anyof_branches_share_reference_other_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "anyOf": [
          {
            "type": "string",
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "type": "number",
            "$ref": "#/$defs/library"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "5",
          "@type": "http://www.w3.org/2001/XMLSchema#normalizedString"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_properties_share_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a": {
        "x-jsonld-id": "https://schema.org/a",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      },
      "b": {
        "x-jsonld-id": "https://schema.org/b",
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a": "x", "b": "y" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/a": [
        {
          "@value": "x",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ],
      "https://schema.org/b": [
        {
          "@value": "y",
          "@type": "http://www.w3.org/2001/XMLSchema#normalizedString"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_flagged_shared_reference_cannot_shadow_upward) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "a": {
        "x-jsonld-id": "https://schema.org/a",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "$ref": "#/$defs/library"
      },
      "b": {
        "x-jsonld-id": "https://schema.org/b",
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString",
        "x-jsonld-override": true
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "a": "x", "b": "y" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/a", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/library/x-jsonld-datatype", "#/properties/a/x-jsonld-datatype",
      "#/$defs/library/x-jsonld-override");
}

TEST(JSONLD_override_enumeration_matched_branch_only) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/currency",
        "$ref": "#/$defs/currency"
      }
    },
    "$defs": {
      "currency": {
        "anyOf": [
          {
            "const": "EUR",
            "x-jsonld-datatype": "https://example.com/vocab/euro"
          },
          {
            "const": "USD",
            "x-jsonld-datatype": "https://example.com/vocab/usd"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "EUR" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/currency": [
        {
          "@value": "EUR",
          "@type": "https://example.com/vocab/euro"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_enumeration_matched_branch_only_second_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/currency",
        "$ref": "#/$defs/currency"
      }
    },
    "$defs": {
      "currency": {
        "anyOf": [
          {
            "const": "EUR",
            "x-jsonld-datatype": "https://example.com/vocab/euro"
          },
          {
            "const": "USD",
            "x-jsonld-datatype": "https://example.com/vocab/usd"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/currency": [
        {
          "@value": "USD",
          "@type": "https://example.com/vocab/usd"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_enumeration_outer_flag_beats_matched_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/currency",
        "x-jsonld-datatype": "https://example.com/vocab/currency-code",
        "x-jsonld-override": true,
        "$ref": "#/$defs/currency"
      }
    },
    "$defs": {
      "currency": {
        "anyOf": [
          {
            "const": "EUR",
            "x-jsonld-datatype": "https://example.com/vocab/euro"
          },
          {
            "const": "USD",
            "x-jsonld-datatype": "https://example.com/vocab/usd"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "EUR" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/currency": [
        {
          "@value": "EUR",
          "@type": "https://example.com/vocab/currency-code"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(
    JSONLD_override_enumeration_outer_flag_beats_matched_branch_second_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/currency",
        "x-jsonld-datatype": "https://example.com/vocab/currency-code",
        "x-jsonld-override": true,
        "$ref": "#/$defs/currency"
      }
    },
    "$defs": {
      "currency": {
        "anyOf": [
          {
            "const": "EUR",
            "x-jsonld-datatype": "https://example.com/vocab/euro"
          },
          {
            "const": "USD",
            "x-jsonld-datatype": "https://example.com/vocab/usd"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "USD" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/currency": [
        {
          "@value": "USD",
          "@type": "https://example.com/vocab/currency-code"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_enumeration_flagged_value_dedupes_with_branch) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/currency",
        "x-jsonld-datatype": "https://example.com/vocab/euro",
        "x-jsonld-override": true,
        "$ref": "#/$defs/currency"
      }
    },
    "$defs": {
      "currency": {
        "anyOf": [
          {
            "const": "EUR",
            "x-jsonld-datatype": "https://example.com/vocab/euro"
          },
          {
            "const": "USD",
            "x-jsonld-datatype": "https://example.com/vocab/usd"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "EUR" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/currency": [
        {
          "@value": "EUR",
          "@type": "https://example.com/vocab/euro"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_parent_flag_does_not_reach_child_location) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": null,
        "x-jsonld-override": true,
        "type": "object",
        "properties": {
          "y": {
            "x-jsonld-id": "https://schema.org/y",
            "$ref": "#/$defs/library"
          }
        }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "y": "hi" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://schema.org/y": [
            {
              "@value": "hi",
              "@type": "http://www.w3.org/2001/XMLSchema#token"
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_items_shadow_every_element) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "type": "array",
        "items": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "a", "b", "c" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "a",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        },
        {
          "@value": "b",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        },
        {
          "@value": "c",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_pattern_properties_shadow_every_property) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "patternProperties": {
      "^p": {
        "x-jsonld-id": "https://schema.org/value",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "p1": "a", "p2": "b" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/value": [
        {
          "@value": "a",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        },
        {
          "@value": "b",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_shadowing_is_edge_wise_not_value_wise) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
            "x-jsonld-override": true,
            "$ref": "#/$defs/first"
          },
          { "$ref": "#/$defs/second" }
        ]
      }
    },
    "$defs": {
      "first": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      },
      "second": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/$defs/second/x-jsonld-datatype",
      "#/properties/x/allOf/0/x-jsonld-override");
}

TEST(JSONLD_override_shadowing_reaches_nested_reference_copies) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
        "x-jsonld-override": true,
        "allOf": [
          { "$ref": "#/$defs/first" },
          { "$ref": "#/$defs/second" }
        ]
      }
    },
    "$defs": {
      "first": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      },
      "second": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi",
          "@type": "http://www.w3.org/2001/XMLSchema#token"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_enumeration_unmatched_is_a_validation_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "currency": {
        "x-jsonld-id": "https://schema.org/currency",
        "$ref": "#/$defs/currency"
      }
    },
    "$defs": {
      "currency": {
        "anyOf": [
          {
            "const": "EUR",
            "x-jsonld-datatype": "https://example.com/vocab/euro"
          },
          {
            "const": "USD",
            "x-jsonld-datatype": "https://example.com/vocab/usd"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "currency": "GBP" })JSON")};

  EXPECT_JSON_LD_INVALID(schema, instance, errors);

  EXPECT_EQ(errors.size(), 3);
  EXPECT_JSON_LD_ERROR(errors, 0, "/currency",
                       "/properties/currency/$ref/anyOf/0/const",
                       "#/$defs/currency/anyOf/0/const",
                       "The string value \"GBP\" was expected to equal the "
                       "string constant \"EUR\"");
  EXPECT_JSON_LD_ERROR(errors, 1, "/currency",
                       "/properties/currency/$ref/anyOf/1/const",
                       "#/$defs/currency/anyOf/1/const",
                       "The string value \"GBP\" was expected to equal the "
                       "string constant \"USD\"");
  EXPECT_JSON_LD_ERROR(errors, 2, "/currency",
                       "/properties/currency/$ref/anyOf",
                       "#/$defs/currency/anyOf",
                       "The string value was expected to validate against at "
                       "least one of the 2 given subschemas");
}

TEST(JSONLD_override_facets_resolve_independently) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": null,
        "x-jsonld-language": "en",
        "x-jsonld-override": true,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "hello" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hello",
          "@language": "en"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_vacuous_tombstone_is_a_no_op) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": null,
        "x-jsonld-override": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_root_flag_shadows_through_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "x-jsonld-type": null,
    "x-jsonld-override": true,
    "$ref": "#/$defs/library",
    "$defs": {
      "library": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Thing",
        "properties": {
          "name": {
            "type": "string",
            "x-jsonld-id": "https://schema.org/name"
          }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "name": "Ada" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/name": [ { "@value": "Ada" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_override_flagged_siblings_never_reconcile) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#token",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          },
          {
            "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#date",
            "x-jsonld-override": true,
            "$ref": "#/$defs/library"
          }
        ]
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#normalizedString"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype",
      "#/properties/x/allOf/0/x-jsonld-override");
}

TEST(JSONLD_override_evaluator_and_template_reuse) {
  sourcemeta::blaze::Tweaks tweaks;
  tweaks.annotations = std::unordered_set<sourcemeta::core::JSON::StringView>(
      sourcemeta::blaze::JSONLD_KEYWORDS.begin(),
      sourcemeta::blaze::JSONLD_KEYWORDS.end());

  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "if": { "pattern": "^2" },
        "then": {
          "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTimeStamp",
          "x-jsonld-override": true,
          "$ref": "#/$defs/library"
        },
        "else": { "$ref": "#/$defs/library" }
      }
    },
    "$defs": {
      "library": {
        "type": "string",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#dateTime"
      }
    }
  })JSON")};

  const auto schema_template{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver,
      sourcemeta::blaze::default_schema_compiler,
      sourcemeta::blaze::Mode::FastValidation, "", "", "", tweaks)};

  const auto instance_first{sourcemeta::core::parse_json(
      R"JSON({ "x": "2026-01-15T10:00:00Z" })JSON")};
  const auto instance_second{sourcemeta::core::parse_json(R"JSON({})JSON")};

  sourcemeta::blaze::Evaluator evaluator;

  const auto outcome_first{
      sourcemeta::blaze::jsonld(evaluator, schema_template, instance_first)};
  const auto outcome_second{
      sourcemeta::blaze::jsonld(evaluator, schema_template, instance_second)};

  sourcemeta::blaze::Evaluator fresh_first;
  const auto fresh_outcome_first{
      sourcemeta::blaze::jsonld(fresh_first, schema_template, instance_first)};
  sourcemeta::blaze::Evaluator fresh_second;
  const auto fresh_outcome_second{sourcemeta::blaze::jsonld(
      fresh_second, schema_template, instance_second)};

  const auto expected_first{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "2026-01-15T10:00:00Z",
          "@type": "http://www.w3.org/2001/XMLSchema#dateTimeStamp"
        }
      ]
    }
  ])JSON")};

  const auto expected_second{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(outcome_first));
  EXPECT_EQ(std::get<sourcemeta::core::JSON>(outcome_first), expected_first);
  EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(outcome_second));
  EXPECT_EQ(std::get<sourcemeta::core::JSON>(outcome_second), expected_second);
  EXPECT_TRUE(
      std::holds_alternative<sourcemeta::core::JSON>(fresh_outcome_first));
  EXPECT_EQ(std::get<sourcemeta::core::JSON>(fresh_outcome_first),
            expected_first);
  EXPECT_TRUE(
      std::holds_alternative<sourcemeta::core::JSON>(fresh_outcome_second));
  EXPECT_EQ(std::get<sourcemeta::core::JSON>(fresh_outcome_second),
            expected_second);
}

TEST(JSONLD_flagship_uri_reference_embedded_resources_absolute) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "x-jsonld-id": "https://schema.org/url",
        "$ref": "https://example.com/uri-reference"
      }
    },
    "$defs": {
      "uri-reference": {
        "$id": "https://example.com/uri-reference",
        "anyOf": [
          { "$ref": "https://example.com/uri" },
          { "$ref": "https://example.com/uri-relative" }
        ]
      },
      "uri": {
        "$id": "https://example.com/uri",
        "type": "string",
        "pattern": "^[a-z][a-z0-9+.-]*:",
        "x-jsonld-self": "{+this}"
      },
      "uri-relative": {
        "$id": "https://example.com/uri-relative",
        "type": "string",
        "not": { "pattern": "^[a-z][a-z0-9+.-]*:" },
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#anyURI"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "link": "https://example.com/thing" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        {
          "@id": "https://example.com/thing"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_flagship_uri_reference_embedded_resources_relative) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "x-jsonld-id": "https://schema.org/url",
        "$ref": "https://example.com/uri-reference"
      }
    },
    "$defs": {
      "uri-reference": {
        "$id": "https://example.com/uri-reference",
        "anyOf": [
          { "$ref": "https://example.com/uri" },
          { "$ref": "https://example.com/uri-relative" }
        ]
      },
      "uri": {
        "$id": "https://example.com/uri",
        "type": "string",
        "pattern": "^[a-z][a-z0-9+.-]*:",
        "x-jsonld-self": "{+this}"
      },
      "uri-relative": {
        "$id": "https://example.com/uri-relative",
        "type": "string",
        "not": { "pattern": "^[a-z][a-z0-9+.-]*:" },
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#anyURI"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "link": "/docs/readme" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        {
          "@value": "/docs/readme",
          "@type": "http://www.w3.org/2001/XMLSchema#anyURI"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_flagship_uri_reference_pointer_references_absolute) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "x-jsonld-id": "https://schema.org/url",
        "$ref": "#/$defs/uri-reference"
      }
    },
    "$defs": {
      "uri-reference": {
        "anyOf": [
          { "$ref": "#/$defs/uri" },
          { "$ref": "#/$defs/uri-relative" }
        ]
      },
      "uri": {
        "type": "string",
        "pattern": "^[a-z][a-z0-9+.-]*:",
        "x-jsonld-self": "{+this}"
      },
      "uri-relative": {
        "type": "string",
        "not": { "pattern": "^[a-z][a-z0-9+.-]*:" },
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#anyURI"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "link": "https://example.com/thing" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        {
          "@id": "https://example.com/thing"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_flagship_uri_reference_pointer_references_relative) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "x-jsonld-id": "https://schema.org/url",
        "$ref": "#/$defs/uri-reference"
      }
    },
    "$defs": {
      "uri-reference": {
        "anyOf": [
          { "$ref": "#/$defs/uri" },
          { "$ref": "#/$defs/uri-relative" }
        ]
      },
      "uri": {
        "type": "string",
        "pattern": "^[a-z][a-z0-9+.-]*:",
        "x-jsonld-self": "{+this}"
      },
      "uri-relative": {
        "type": "string",
        "not": { "pattern": "^[a-z][a-z0-9+.-]*:" },
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#anyURI"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "link": "/docs/readme" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        {
          "@value": "/docs/readme",
          "@type": "http://www.w3.org/2001/XMLSchema#anyURI"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_flagship_uri_reference_consumer_demotion_absolute) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "x-jsonld-id": "https://schema.org/url",
        "x-jsonld-self": null,
        "x-jsonld-override": true,
        "$ref": "https://example.com/uri-reference"
      }
    },
    "$defs": {
      "uri-reference": {
        "$id": "https://example.com/uri-reference",
        "anyOf": [
          { "$ref": "https://example.com/uri" },
          { "$ref": "https://example.com/uri-relative" }
        ]
      },
      "uri": {
        "$id": "https://example.com/uri",
        "type": "string",
        "pattern": "^[a-z][a-z0-9+.-]*:",
        "x-jsonld-self": "{+this}"
      },
      "uri-relative": {
        "$id": "https://example.com/uri-relative",
        "type": "string",
        "not": { "pattern": "^[a-z][a-z0-9+.-]*:" },
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#anyURI"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "link": "https://example.com/thing" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        {
          "@value": "https://example.com/thing"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_flagship_uri_reference_consumer_demotion_relative) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "link": {
        "x-jsonld-id": "https://schema.org/url",
        "x-jsonld-self": null,
        "x-jsonld-override": true,
        "$ref": "https://example.com/uri-reference"
      }
    },
    "$defs": {
      "uri-reference": {
        "$id": "https://example.com/uri-reference",
        "anyOf": [
          { "$ref": "https://example.com/uri" },
          { "$ref": "https://example.com/uri-relative" }
        ]
      },
      "uri": {
        "$id": "https://example.com/uri",
        "type": "string",
        "pattern": "^[a-z][a-z0-9+.-]*:",
        "x-jsonld-self": "{+this}"
      },
      "uri-relative": {
        "$id": "https://example.com/uri-relative",
        "type": "string",
        "not": { "pattern": "^[a-z][a-z0-9+.-]*:" },
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#anyURI"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "link": "/docs/readme" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/url": [
        {
          "@value": "/docs/readme",
          "@type": "http://www.w3.org/2001/XMLSchema#anyURI"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_exhaustive_without_whitelist_collects_standard_annotations) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "https://schema.org/Person",
    "properties": {
      "name": { "type": "string", "x-jsonld-id": "https://schema.org/name" },
      "tags": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/keywords",
        "items": { "type": "string" }
      }
    }
  })JSON")};

  const auto schema_template{
      sourcemeta::blaze::compile(schema, sourcemeta::core::schema_walker,
                                 sourcemeta::core::schema_resolver,
                                 sourcemeta::blaze::default_schema_compiler,
                                 sourcemeta::blaze::Mode::Exhaustive)};

  const auto instance{sourcemeta::core::parse_json(
      R"JSON({ "name": "Ada", "tags": [ "x", "y" ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@type": [ "https://schema.org/Person" ],
      "https://schema.org/keywords": [
        { "@value": "x" },
        { "@value": "y" }
      ],
      "https://schema.org/name": [ { "@value": "Ada" } ]
    }
  ])JSON")};

  sourcemeta::blaze::Evaluator evaluator;
  const auto outcome{
      sourcemeta::blaze::jsonld(evaluator, schema_template, instance)};

  EXPECT_TRUE(std::holds_alternative<sourcemeta::core::JSON>(outcome));
  const auto &document{std::get<sourcemeta::core::JSON>(outcome)};
  EXPECT_EQ(document, expected);
  EXPECT_TRUE(sourcemeta::core::jsonld_is_expanded(document));
}

TEST(JSONLD_type_null_without_override_keeps_referenced_type) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": null,
        "$ref": "#/$defs/library"
      }
    },
    "$defs": {
      "library": {
        "type": "object",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@type": [ "https://schema.org/Thing" ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_language_null_without_override_is_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": null
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "hi" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@value": "hi"
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_origins_override_boolean_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-override": 1 }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Override,
      "The value of x-jsonld-override must be a boolean",
      "#/properties/x/x-jsonld-override");
}

TEST(JSONLD_origins_id_iri_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-id": "not an iri" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-id must be an absolute IRI",
      "#/properties/x/x-jsonld-id");
}

TEST(JSONLD_origins_reverse_iri_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-reverse": "not an iri" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "The value of x-jsonld-reverse must be an absolute IRI",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_origins_type_iri_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": "not an iri"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_origins_type_iri_array_element) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-type": [ "https://schema.org/Thing", "not an iri" ]
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Type,
      "The value of x-jsonld-type must be an absolute IRI", "#/x-jsonld-type");
}

TEST(JSONLD_origins_datatype_iri_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-datatype": "not an iri" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "The value of x-jsonld-datatype must be an absolute IRI",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_origins_language_canonical_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-language": "en-us" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "The value of x-jsonld-language must be a canonical BCP 47 language tag",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_origins_direction_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-direction": "up" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      R"(The value of x-jsonld-direction must be "ltr" or "rtl")",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_origins_json_boolean_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-json": "yes" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "The value of x-jsonld-json must be a boolean",
      "#/properties/x/x-jsonld-json");
}

TEST(JSONLD_origins_graph_boolean_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-graph": "yes" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Graph,
      "The value of x-jsonld-graph must be a boolean",
      "#/properties/x/x-jsonld-graph");
}

TEST(JSONLD_origins_container_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-container": "@graph" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      R"(The value of x-jsonld-container must be "@list", "@set", "@language", or "@index")",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_origins_self_template_value) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-self": "{unclosed" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "The value of x-jsonld-self must be a URI Template",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_datatype_conflict) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-datatype": "https://example.com/A" },
          { "x-jsonld-datatype": "https://example.com/B" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype");
}

TEST(JSONLD_origins_language_conflict) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-language": "en" },
          { "x-jsonld-language": "fr" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "A JSON-LD language cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-language",
      "#/properties/x/allOf/1/x-jsonld-language");
}

TEST(JSONLD_origins_direction_conflict) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-direction": "ltr" },
          { "x-jsonld-direction": "rtl" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      "A JSON-LD direction cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-direction",
      "#/properties/x/allOf/1/x-jsonld-direction");
}

TEST(JSONLD_origins_container_conflict) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-container": "@list" },
          { "x-jsonld-container": "@set" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-container",
      "#/properties/x/allOf/1/x-jsonld-container");
}

TEST(JSONLD_origins_self_conflict) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-self": "https://example.com/a/{this}" },
          { "x-jsonld-self": "https://example.com/b/{this}" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-self",
      "#/properties/x/allOf/1/x-jsonld-self");
}

TEST(JSONLD_origins_json_tombstone_conflict_reports_inert_override) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-json": true },
          { "x-jsonld-override": true, "x-jsonld-json": null }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal flag cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-json",
      "#/properties/x/allOf/1/x-jsonld-json",
      "#/properties/x/allOf/1/x-jsonld-override");
}

TEST(JSONLD_origins_graph_tombstone_conflict_reports_inert_override) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-graph": true },
          { "x-jsonld-override": true, "x-jsonld-graph": null }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Graph,
      "A JSON-LD graph flag cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-graph",
      "#/properties/x/allOf/1/x-jsonld-graph",
      "#/properties/x/allOf/1/x-jsonld-override");
}

TEST(JSONLD_origins_datatype_conflict_reports_inert_override) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-datatype": "https://example.com/A" },
          {
            "x-jsonld-override": true,
            "x-jsonld-datatype": "https://example.com/B"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-override");
}

TEST(
    JSONLD_origins_datatype_conflict_both_marked_reports_first_inert_override) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-datatype": "https://example.com/A"
          },
          {
            "x-jsonld-override": true,
            "x-jsonld-datatype": "https://example.com/B"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype",
      "#/properties/x/allOf/0/x-jsonld-override");
}

TEST(JSONLD_origins_datatype_conflict_through_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "referenced": { "x-jsonld-datatype": "https://example.com/A" }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "$ref": "#/$defs/referenced" },
          {
            "x-jsonld-override": true,
            "x-jsonld-datatype": "https://example.com/B"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_INERT_OVERRIDE(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/referenced/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-datatype",
      "#/properties/x/allOf/1/x-jsonld-override");
}

TEST(JSONLD_origins_datatype_conflict_dedupes_shared_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "referenced": { "x-jsonld-datatype": "https://example.com/A" }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "$ref": "#/$defs/referenced" },
          { "$ref": "#/$defs/referenced" },
          { "x-jsonld-datatype": "https://example.com/B" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "#/$defs/referenced/x-jsonld-datatype",
      "#/properties/x/allOf/2/x-jsonld-datatype");
}

TEST(JSONLD_origins_container_exclusivity) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list",
        "x-jsonld-datatype": "https://example.com/A"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_origins_json_exclusivity) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_origins_self_carries_literal_facet) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}",
        "x-jsonld-datatype": "https://example.com/A"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity cannot carry a datatype, language, or "
      "direction",
      "#/properties/x/x-jsonld-self", "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_origins_self_on_array) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": [] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity can only be assigned to an object or scalar "
      "value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_type_on_scalar) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "https://schema.org/Thing"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/x/x-jsonld-type");
}

TEST(JSONLD_origins_graph_on_scalar) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-graph": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Graph,
      "A JSON-LD graph flag can only be assigned to an object value",
      "#/properties/x/x-jsonld-graph");
}

TEST(JSONLD_origins_datatype_on_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "https://example.com/A"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_origins_duplicate_datatype_cites_first_declaration) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-datatype": "https://example.com/A" },
          { "x-jsonld-datatype": "https://example.com/A" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "#/properties/x/allOf/0/x-jsonld-datatype");
}

TEST(JSONLD_origins_duplicate_type_cites_first_declaration) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-type": "https://schema.org/Thing" },
          { "x-jsonld-type": "https://schema.org/Thing" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/properties/x/allOf/0/x-jsonld-type");
}

TEST(JSONLD_origins_conflict_across_embedded_resource) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "embedded": {
        "$id": "https://example.com/embedded",
        "type": "string",
        "x-jsonld-datatype": "https://example.com/A"
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "https://example.com/B",
        "$ref": "https://example.com/embedded"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "https://example.com/embedded#/x-jsonld-datatype",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_origins_resolved_schema_annotation_cites_remote_location) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "$ref": "https://example.com/remote"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER(
      test_resolver, schema, instance, "/x",
      sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype can only be assigned to a scalar value",
      "https://example.com/remote#/x-jsonld-datatype");
}

TEST(JSONLD_origins_conflict_across_resolved_schema) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "https://example.com/B",
        "$ref": "https://example.com/remote"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_RESOLVER_AND_CONFLICT(
      test_resolver, schema, instance, "/x",
      sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot be assigned more than one value",
      "https://example.com/remote#/x-jsonld-datatype",
      "#/properties/x/x-jsonld-datatype");
}

TEST(JSONLD_origins_language_on_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "A JSON-LD language can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_origins_direction_on_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-direction": "ltr"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      "A JSON-LD direction can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_origins_datatype_carries_language) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-datatype": "https://example.com/A",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Datatype,
      "A JSON-LD datatype cannot carry a language or direction",
      "#/properties/x/x-jsonld-datatype", "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_origins_language_on_number) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-language": "en"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Language,
      "A JSON-LD language can only be assigned to a string value",
      "#/properties/x/x-jsonld-language");
}

TEST(JSONLD_origins_direction_on_number) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-direction": "ltr"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Direction,
      "A JSON-LD direction can only be assigned to a string value",
      "#/properties/x/x-jsonld-direction");
}

TEST(JSONLD_origins_predicate_on_document_root) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "x-jsonld-id": "https://schema.org/x"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({})JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to the document root",
      "#/x-jsonld-id");
}

TEST(JSONLD_origins_predicate_on_array_element) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "items": { "x-jsonld-id": "https://schema.org/x" }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ "v" ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x/0", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to an array element",
      "#/properties/x/items/x-jsonld-id");
}

TEST(JSONLD_origins_predicate_on_container_member) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@index",
        "additionalProperties": {
          "x-jsonld-id": "https://schema.org/member"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "a": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/a", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD predicate cannot be assigned to a container member",
      "#/properties/x/additionalProperties/x-jsonld-id",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_origins_reverse_on_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-reverse": "https://schema.org/hasPart" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Predicate,
      "A JSON-LD reverse predicate can only point to a node or an array of "
      "nodes",
      "#/properties/x/x-jsonld-reverse");
}

TEST(JSONLD_origins_self_unbound_variable) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{foo}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable must bind to an instance "
      "value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_self_null_member_binding) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "id": null } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable cannot bind to a null value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_self_non_string_binding) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{id}"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "id": 42 } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable can only bind to a string "
      "value",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_self_empty_string_binding) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity template variable cannot bind to an empty "
      "string",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_self_non_iri_expansion) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "{this}"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Self,
      "A JSON-LD self identity must expand to an absolute IRI",
      "#/properties/x/x-jsonld-self");
}

TEST(JSONLD_origins_container_on_scalar) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD list or set container can only be assigned to an array "
      "value",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_origins_language_container_on_scalar) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language or index container can only be assigned to an "
      "object value",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_origins_language_container_invalid_key) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "not a tag": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires canonical BCP 47 language tag "
      "keys",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_origins_language_container_object_member) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": {} } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container requires string or null members",
      "#/properties/x/x-jsonld-container");
}

TEST(JSONLD_origins_language_container_member_annotation) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "properties": {
          "en": { "x-jsonld-datatype": "https://example.com/A" }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/en", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/properties/en/x-jsonld-datatype");
}

TEST(JSONLD_value_promotes_number_to_quantity_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "height": {
        "type": "number",
        "x-jsonld-id": "https://schema.org/height",
        "x-jsonld-type": "http://qudt.org/schema/qudt/Quantity",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/M"
          }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "height": 1.85 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/height": [
        {
          "@type": [ "http://qudt.org/schema/qudt/Quantity" ],
          "http://qudt.org/schema/qudt/value": [ { "@value": 1.85 } ],
          "http://qudt.org/schema/qudt/hasUnit": [
            { "@id": "http://qudt.org/vocab/unit/M" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_promotion_through_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "metre": {
        "type": "number",
        "x-jsonld-type": "http://qudt.org/schema/qudt/Quantity",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/M"
          }
        }
      }
    },
    "properties": {
      "height": {
        "x-jsonld-id": "https://schema.org/height",
        "$ref": "#/$defs/metre"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "height": 1.85 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/height": [
        {
          "@type": [ "http://qudt.org/schema/qudt/Quantity" ],
          "http://qudt.org/schema/qudt/value": [ { "@value": 1.85 } ],
          "http://qudt.org/schema/qudt/hasUnit": [
            { "@id": "http://qudt.org/vocab/unit/M" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_alone_is_a_blank_node_with_one_edge) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": "v" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_boolean_scalar) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": true })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": true } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_with_self_is_a_named_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@id": "https://example.com/v",
          "https://example.com/carries": [ { "@value": "v" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_with_datatype_in_same_schema_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1.85 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "http://qudt.org/schema/qudt/value": [
            {
              "@value": "1.85",
              "@type": "http://www.w3.org/2001/XMLSchema#decimal"
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_with_language_in_same_schema_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-language": "fr"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": "salut" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [
            { "@value": "salut", "@language": "fr" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_with_direction_in_same_schema_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-direction": "rtl"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [
            { "@value": "v", "@direction": "rtl" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_with_datatype_consented_by_overriding_enclosure) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "typed": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-value": "http://qudt.org/schema/qudt/value",
            "$ref": "#/$defs/typed"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1.85 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "http://qudt.org/schema/qudt/value": [
            {
              "@value": "1.85",
              "@type": "http://www.w3.org/2001/XMLSchema#decimal"
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_on_null_is_dropped) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-type": "http://qudt.org/schema/qudt/Quantity",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/M"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": null })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_anonymous_root_scalar_is_omitted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "number",
    "x-jsonld-value": "http://qudt.org/schema/qudt/value"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON(1.85)JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_named_root_scalar_is_kept) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "x-jsonld-self": "https://example.com/quantity/{this}",
    "x-jsonld-value": "http://qudt.org/schema/qudt/value"
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON("m1")JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@id": "https://example.com/quantity/m1",
      "http://qudt.org/schema/qudt/value": [ { "@value": "m1" } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_array_elements_promote_individually) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "items": {
          "x-jsonld-value": "http://qudt.org/schema/qudt/value"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1, 2 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "http://qudt.org/schema/qudt/value": [ { "@value": 1 } ] },
        { "http://qudt.org/schema/qudt/value": [ { "@value": 2 } ] }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_array_elements_promote_inside_list_container) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list",
        "items": {
          "x-jsonld-value": "http://qudt.org/schema/qudt/value"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1, 2 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@list": [
            { "http://qudt.org/schema/qudt/value": [ { "@value": 1 } ] },
            { "http://qudt.org/schema/qudt/value": [ { "@value": 2 } ] }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_reverse_edge_to_promoted_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/hasPart": [
          {
            "http://qudt.org/schema/qudt/value": [ { "@value": 5 } ]
          }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_reverse_edge_to_array_of_promoted_nodes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-reverse": "https://schema.org/hasPart",
        "items": {
          "x-jsonld-value": "http://qudt.org/schema/qudt/value"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 5 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "@reverse": {
        "https://schema.org/hasPart": [
          {
            "http://qudt.org/schema/qudt/value": [ { "@value": 5 } ]
          }
        ]
      }
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_types_merge_from_multiple_branches) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "allOf": [
          { "x-jsonld-type": "http://qudt.org/schema/qudt/Quantity" },
          { "x-jsonld-type": "https://example.com/Measurement" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@type": [
            "http://qudt.org/schema/qudt/Quantity",
            "https://example.com/Measurement"
          ],
          "http://qudt.org/schema/qudt/value": [ { "@value": 5 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_without_edge_or_identity_is_omitted) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-value": "http://qudt.org/schema/qudt/value"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 5 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_on_object_node) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        },
        "properties": {
          "name": { "x-jsonld-id": "https://schema.org/name" }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "name": "Ada" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://schema.org/name": [ { "@value": "Ada" } ],
          "https://example.com/status": [ { "@value": "REC" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_on_named_reference) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "string",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-self": "https://example.com/{this}",
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@id": "https://example.com/v",
          "https://example.com/status": [ { "@value": "REC" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_literal_forms) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/text": "plain",
          "https://example.com/count": 2,
          "https://example.com/flag": true,
          "https://example.com/factor": {
            "@value": 0.5,
            "@type": "http://www.w3.org/2001/XMLSchema#decimal"
          },
          "https://example.com/label": {
            "@value": "metre",
            "@language": "en"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/count": [ { "@value": 2 } ],
          "https://example.com/factor": [
            {
              "@value": "0.5",
              "@type": "http://www.w3.org/2001/XMLSchema#decimal"
            }
          ],
          "https://example.com/flag": [ { "@value": true } ],
          "https://example.com/label": [
            { "@value": "metre", "@language": "en" }
          ],
          "https://example.com/text": [ { "@value": "plain" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_array_entry_multiple_terms) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/seeAlso": [
            { "@id": "https://example.com/a" },
            { "@id": "https://example.com/b" }
          ]
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/seeAlso": [
            { "@id": "https://example.com/a" },
            { "@id": "https://example.com/b" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_maps_union_by_key_across_branches) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "allOf": [
          {
            "x-jsonld-constants": {
              "https://example.com/base": { "@id": "https://example.com/a" }
            }
          },
          {
            "x-jsonld-constants": {
              "https://example.com/derived": { "@id": "https://example.com/b" }
            }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/base": [ { "@id": "https://example.com/a" } ],
          "https://example.com/derived": [ { "@id": "https://example.com/b" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_same_key_terms_fan_out) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "allOf": [
          {
            "x-jsonld-constants": {
              "https://example.com/unit": { "@id": "https://example.com/a" }
            }
          },
          {
            "x-jsonld-constants": {
              "https://example.com/unit": { "@id": "https://example.com/b" }
            }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/unit": [
            { "@id": "https://example.com/a" },
            { "@id": "https://example.com/b" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_identical_terms_dedupe_across_branches) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "allOf": [
          {
            "x-jsonld-constants": {
              "https://example.com/unit": { "@id": "https://example.com/a" }
            }
          },
          {
            "x-jsonld-constants": {
              "https://example.com/unit": [ { "@id": "https://example.com/a" } ]
            }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/unit": [ { "@id": "https://example.com/a" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_scalar_sugar_dedupes_with_value_object) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "allOf": [
          {
            "x-jsonld-constants": {
              "https://example.com/status": "REC"
            }
          },
          {
            "x-jsonld-constants": {
              "https://example.com/status": { "@value": "REC" }
            }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/status": [ { "@value": "REC" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_diamond_reference_dedupes) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "library": {
        "x-jsonld-constants": {
          "https://example.com/unit": { "@id": "https://example.com/a" }
        }
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "allOf": [
          { "$ref": "#/$defs/library" },
          { "$ref": "#/$defs/library" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/unit": [ { "@id": "https://example.com/a" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_cross_numeric_terms_dedupe) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "allOf": [
          {
            "x-jsonld-constants": { "https://example.com/count": 1 }
          },
          {
            "x-jsonld-constants": { "https://example.com/count": 1.0 }
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 2 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 2 } ],
          "https://example.com/count": [ { "@value": 1 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_empty_map_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {}
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_empty_array_entry_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/seeAlso": []
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_key_collides_with_value_predicate) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/carries": 99
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 }, { "@value": 99 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_whole_keyword_null_without_override_is_ignored) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": null
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_whole_keyword_tombstone_clears_referenced_constants) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "library": {
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/unit": { "@id": "https://example.com/a" }
        }
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-constants": null,
            "$ref": "#/$defs/library"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_unit_swap_split_spelling) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "metre": {
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/M"
          }
        }
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/FT"
          }
        },
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-constants": {
              "http://qudt.org/schema/qudt/hasUnit": null
            },
            "$ref": "#/$defs/metre"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "http://qudt.org/schema/qudt/value": [ { "@value": 1 } ],
          "http://qudt.org/schema/qudt/hasUnit": [
            { "@id": "http://qudt.org/vocab/unit/FT" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_per_key_tombstone_keeps_other_keys) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "library": {
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/unit": { "@id": "https://example.com/a" },
          "https://example.com/status": "REC"
        }
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-constants": {
              "https://example.com/unit": null
            },
            "$ref": "#/$defs/library"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ],
          "https://example.com/status": [ { "@value": "REC" } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_triple_tombstone_restores_plain_literal) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "metre": {
        "x-jsonld-type": "http://qudt.org/schema/qudt/Quantity",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/M"
          }
        }
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-value": null,
            "x-jsonld-type": null,
            "x-jsonld-constants": null,
            "$ref": "#/$defs/metre"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1.85 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": 1.85 } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_on_graph_object_land_on_inner_subject) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-graph": true,
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        },
        "properties": {
          "name": { "x-jsonld-id": "https://schema.org/name" }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "name": "Ada" } })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "@graph": [
            {
              "https://schema.org/name": [ { "@value": "Ada" } ],
              "https://example.com/status": [ { "@value": "REC" } ]
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_non_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-value": 1 }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "The value of x-jsonld-value must be an absolute IRI",
      "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_value_relative_iri_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-value": "carries" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "The value of x-jsonld-value must be an absolute IRI",
      "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_value_empty_string_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": { "x-jsonld-value": "" }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "The value of x-jsonld-value must be an absolute IRI",
      "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_value_rdf_type_predicate_is_emitted_as_written) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "http://www.w3.org/1999/02/22-rdf-syntax-ns#type"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "http://www.w3.org/1999/02/22-rdf-syntax-ns#type": [
            { "@value": "v" }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_conflict_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-value": "https://example.com/a" },
          { "x-jsonld-value": "https://example.com/b" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate cannot be assigned more than one value",
      "#/properties/x/allOf/0/x-jsonld-value",
      "#/properties/x/allOf/1/x-jsonld-value");
}

TEST(JSONLD_value_identical_declarations_dedupe) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-value": "https://example.com/carries" },
          { "x-jsonld-value": "https://example.com/carries" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "https://example.com/carries": [ { "@value": 1 } ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_value_on_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": {} })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_value_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate can only be assigned to a scalar value",
      "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_value_with_graph_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-graph": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate cannot be combined with a graph flag",
      "#/properties/x/x-jsonld-value", "#/properties/x/x-jsonld-graph");
}

TEST(JSONLD_value_with_json_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-json": true
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_constants_with_json_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::JSON,
      "A JSON-LD JSON literal can only be combined with predicate "
      "annotations",
      "#/properties/x/x-jsonld-json", "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_value_with_container_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list",
        "x-jsonld-value": "https://example.com/carries"
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-value");
}

TEST(JSONLD_constants_with_container_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@list",
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD container can only be combined with predicate annotations",
      "#/properties/x/x-jsonld-container", "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_alone_on_scalar_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A JSON-LD constants fragment requires an object value, a value "
      "predicate, or a self identity",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_alone_on_array_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-constants": {
          "https://example.com/status": "REC"
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A JSON-LD constants fragment requires an object value, a value "
      "predicate, or a self identity",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_value_lone_tombstone_strands_constants) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "metre": {
        "x-jsonld-value": "http://qudt.org/schema/qudt/value",
        "x-jsonld-constants": {
          "http://qudt.org/schema/qudt/hasUnit": {
            "@id": "http://qudt.org/vocab/unit/M"
          }
        }
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-value": null,
            "$ref": "#/$defs/metre"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A JSON-LD constants fragment requires an object value, a value "
      "predicate, or a self identity",
      "#/$defs/metre/x-jsonld-constants");
}

TEST(JSONLD_value_lone_tombstone_strands_type) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "metre": {
        "x-jsonld-type": "http://qudt.org/schema/qudt/Quantity",
        "x-jsonld-value": "http://qudt.org/schema/qudt/value"
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-value": null,
            "$ref": "#/$defs/metre"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Type,
      "A JSON-LD type can only be assigned to an object value",
      "#/$defs/metre/x-jsonld-type");
}

TEST(JSONLD_constants_unmarked_null_entry_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/unit": null
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A JSON-LD constants entry can only be null inside an overriding "
      "schema object",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_value_cross_path_datatype_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-value": "http://qudt.org/schema/qudt/value" },
          { "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate cannot adopt a datatype from an unrelated "
      "schema object",
      "#/properties/x/allOf/0/x-jsonld-value",
      "#/properties/x/allOf/1/x-jsonld-datatype");
}

TEST(JSONLD_value_cross_path_language_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-value": "https://example.com/carries" },
          { "x-jsonld-language": "en" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate cannot adopt a language from an unrelated "
      "schema object",
      "#/properties/x/allOf/0/x-jsonld-value",
      "#/properties/x/allOf/1/x-jsonld-language");
}

TEST(JSONLD_value_cross_path_direction_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-value": "https://example.com/carries" },
          { "x-jsonld-direction": "rtl" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate cannot adopt a direction from an unrelated "
      "schema object",
      "#/properties/x/allOf/0/x-jsonld-value",
      "#/properties/x/allOf/1/x-jsonld-direction");
}

TEST(JSONLD_value_cross_path_self_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          { "x-jsonld-value": "https://example.com/carries" },
          { "x-jsonld-self": "https://example.com/{this}" }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": "v" })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::ValuePredicate,
      "A JSON-LD value predicate cannot fuse with a self identity from an "
      "unrelated schema object",
      "#/properties/x/allOf/0/x-jsonld-value",
      "#/properties/x/allOf/1/x-jsonld-self");
}

TEST(JSONLD_value_language_container_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "object",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@language",
        "properties": {
          "en": { "x-jsonld-value": "https://example.com/carries" }
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": { "en": "v" } })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR_WITH_CONFLICT(
      schema, instance, "/x/en", sourcemeta::blaze::JSONLDFacet::Container,
      "A JSON-LD language container member cannot carry a JSON-LD annotation",
      "#/properties/x/x-jsonld-container",
      "#/properties/x/properties/en/x-jsonld-value");
}

TEST(JSONLD_constants_non_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": "not a fragment"
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/x",
                                  sourcemeta::blaze::JSONLDFacet::Constants,
                                  "A constants fragment must be an object",
                                  "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_array_value_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": []
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(schema, instance, "/x",
                                  sourcemeta::blaze::JSONLDFacet::Constants,
                                  "A constants fragment must be an object",
                                  "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_type_keyword_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "@type": "http://qudt.org/schema/qudt/Quantity"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment cannot declare node types",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_rdf_type_predicate_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "http://www.w3.org/1999/02/22-rdf-syntax-ns#type": {
            "@id": "http://qudt.org/schema/qudt/Quantity"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment cannot declare node types",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_id_keyword_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "@id": "https://example.com/a"
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment cannot declare a node identifier",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_keyword_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "@context": {}
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment key cannot be a keyword",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_relative_key_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "unit": { "@id": "https://example.com/a" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment key must be an absolute IRI",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_node_reference_with_properties_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/seeAlso": {
            "@id": "https://example.com/a",
            "https://example.com/comment": "x"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A node reference can only carry an identifier",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_blank_node_reference_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/seeAlso": { "@id": "_:b0" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A node reference identifier must be an absolute IRI",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_list_term_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/list": { "@list": [ 1, 2 ] }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment term must be a scalar, a node reference, or a "
      "value object",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_null_array_element_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/seeAlso": [ null ]
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A constants fragment term must be a scalar, a node reference, or a "
      "value object",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_null_value_object_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/status": { "@value": null }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A value object value must be a non-null scalar",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_type_and_language_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/label": {
            "@value": "metre",
            "@type": "http://www.w3.org/2001/XMLSchema#string",
            "@language": "en"
          }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A value object cannot combine a type and a language",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_language_on_number_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/label": { "@value": 1, "@language": "en" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A value object language requires a string value",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_non_canonical_language_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/label": { "@value": "metre", "@language": "en-us" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A value object language must be a canonical BCP 47 language tag",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_json_literal_type_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/data": { "@value": "x", "@type": "@json" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A value object type cannot be the JSON literal type",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_constants_value_object_index_member_is_a_resolution_error) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-value": "https://example.com/carries",
        "x-jsonld-constants": {
          "https://example.com/status": { "@value": "x", "@index": "a" }
        }
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  EXPECT_JSON_LD_RESOLUTION_ERROR(
      schema, instance, "/x", sourcemeta::blaze::JSONLDFacet::Constants,
      "A value object can only carry a value, a type, and a language",
      "#/properties/x/x-jsonld-constants");
}

TEST(JSONLD_value_retargeting_consent_survives_demotion) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "$defs": {
      "typed": {
        "x-jsonld-datatype": "http://www.w3.org/2001/XMLSchema#decimal"
      }
    },
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "allOf": [
          {
            "x-jsonld-override": true,
            "x-jsonld-value": "http://qudt.org/schema/qudt/value",
            "x-jsonld-graph": null,
            "$ref": "#/$defs/typed"
          }
        ]
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1.85 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        {
          "http://qudt.org/schema/qudt/value": [
            {
              "@value": "1.85",
              "@type": "http://www.w3.org/2001/XMLSchema#decimal"
            }
          ]
        }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_empty_map_with_json_literal_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-json": true,
        "x-jsonld-constants": {}
      }
    }
  })JSON")};

  const auto instance{sourcemeta::core::parse_json(R"JSON({ "x": 1 })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [
        { "@value": 1, "@type": "@json" }
      ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_empty_map_with_container_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-constants": {}
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": 1 } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}

TEST(JSONLD_constants_empty_array_entry_with_container_is_a_noop) {
  const auto schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "x": {
        "type": "array",
        "x-jsonld-id": "https://schema.org/x",
        "x-jsonld-container": "@set",
        "x-jsonld-constants": {
          "https://example.com/seeAlso": []
        }
      }
    }
  })JSON")};

  const auto instance{
      sourcemeta::core::parse_json(R"JSON({ "x": [ 1 ] })JSON")};

  const auto expected{sourcemeta::core::parse_json(R"JSON([
    {
      "https://schema.org/x": [ { "@value": 1 } ]
    }
  ])JSON")};

  EXPECT_JSON_LD_VALUE(schema, instance, expected);
}
