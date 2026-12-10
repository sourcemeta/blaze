#ifndef SOURCEMETA_BLAZE_ALTERSCHEMA_TEST_UTILS_H_
#define SOURCEMETA_BLAZE_ALTERSCHEMA_TEST_UTILS_H_

#include <sourcemeta/blaze/alterschema.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/jsonschema.h>

#include <tuple>  // std::tuple, std::get
#include <vector> // std::vector

static auto alterschema_test_resolver(std::string_view identifier)
    -> sourcemeta::core::SchemaResolverResult {
  if (identifier ==
      "https://sourcemeta.com/2020-12-custom-vocabulary-optional") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/2020-12-custom-vocabulary-optional",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://sourcemeta.com/2020-12-custom-vocabulary-optional": false
      }
    })JSON");
  } else if (identifier == "https://example.com/") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "string"
    })JSON");
  } else if (identifier == "https://example.com/external") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/external",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "string"
    })JSON");
  } else if (identifier == "https://example.com/external-with-defs") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/external-with-defs",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$defs": {
        "foo": { "type": "string" }
      }
    })JSON");
  } else if (identifier == "ref.schema.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "ref.schema.json",
      "$schema": "https://json-schema.org/draft/2020-12/schema"
    })JSON");
  } else if (identifier == "https://example.com/ref.json") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/ref.json",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "type": "integer"
    })JSON");
  } else if (identifier ==
             "https://sourcemeta.com/2020-12-validation-without-applicator") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/2020-12-validation-without-applicator",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true
      }
    })JSON");
  } else if (identifier ==
             "https://sourcemeta.com/2020-12-applicator-without-validation") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://sourcemeta.com/2020-12-applicator-without-validation",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true
      }
    })JSON");
  } else if (identifier ==
             "https://example.com/unsupported-vocabulary-metaschema") {
    return sourcemeta::core::parse_json(R"JSON({
      "$id": "https://example.com/unsupported-vocabulary-metaschema",
      "$schema": "https://json-schema.org/draft/2020-12/schema",
      "$vocabulary": {
        "https://json-schema.org/draft/2020-12/vocab/core": true,
        "https://json-schema.org/draft/2020-12/vocab/applicator": true,
        "https://json-schema.org/draft/2020-12/vocab/validation": true,
        "https://json-schema.org/draft/2020-12/vocab/meta-data": true,
        "https://example.com/vocab/unsupported-fictional": true
      }
    })JSON");
  } else {
    return sourcemeta::core::schema_resolver(identifier);
  }
}

#define LINT_WITHOUT_FIX(document, result, traces)                             \
  std::vector<                                                                 \
      std::tuple<sourcemeta::core::Pointer, std::string, std::string,          \
                 sourcemeta::blaze::SchemaTransformRule::Result, bool>>        \
      traces;                                                                  \
  sourcemeta::blaze::SchemaTransformer bundle;                                 \
  sourcemeta::blaze::add(bundle, sourcemeta::blaze::AlterSchemaMode::Linter);  \
  const auto result = bundle.check(                                            \
      document, sourcemeta::core::schema_walker, alterschema_test_resolver,    \
      [&traces](const auto &pointer, const auto &name, const auto &message,    \
                const auto &outcome, const auto &fixable) {                    \
        traces.emplace_back(pointer, name, message, outcome, fixable);         \
      });

#define LINT_WITHOUT_FIX_WITH_DEFAULT_DIALECT(document, result, traces,        \
                                              default_dialect)                 \
  std::vector<                                                                 \
      std::tuple<sourcemeta::core::Pointer, std::string, std::string,          \
                 sourcemeta::blaze::SchemaTransformRule::Result, bool>>        \
      traces;                                                                  \
  sourcemeta::blaze::SchemaTransformer bundle;                                 \
  sourcemeta::blaze::add(bundle, sourcemeta::blaze::AlterSchemaMode::Linter);  \
  const auto result = bundle.check(                                            \
      document, sourcemeta::core::schema_walker, alterschema_test_resolver,    \
      [&traces](const auto &pointer, const auto &name, const auto &message,    \
                const auto &outcome, const auto &fixable) {                    \
        traces.emplace_back(pointer, name, message, outcome, fixable);         \
      },                                                                       \
      (default_dialect));

#define EXPECT_LINT_TRACE(traces, index, pointer, name, message, fixable)      \
  EXPECT_EQ(sourcemeta::core::to_string(std::get<0>((traces).at(index))),      \
            (pointer));                                                        \
  EXPECT_EQ(std::get<1>((traces).at(index)), (name));                          \
  EXPECT_EQ(std::get<2>((traces).at(index)), (message));                       \
  EXPECT_EQ(std::get<4>((traces).at(index)), (fixable));

#define LINT_AND_FIX(document, result, traces)                                 \
  std::vector<                                                                 \
      std::tuple<sourcemeta::core::Pointer, std::string, std::string,          \
                 sourcemeta::blaze::SchemaTransformRule::Result, bool>>        \
      traces;                                                                  \
  sourcemeta::blaze::SchemaTransformer bundle;                                 \
  sourcemeta::blaze::add(bundle, sourcemeta::blaze::AlterSchemaMode::Linter);  \
  const auto result = bundle.apply(                                            \
      document, sourcemeta::core::schema_walker, alterschema_test_resolver,    \
      [&traces](const auto &pointer, const auto &name, const auto &message,    \
                const auto &outcome, const auto &fixable) {                    \
        traces.emplace_back(pointer, name, message, outcome, fixable);         \
      });

#define LINT_AND_FIX_WITH_DEFAULT_DIALECT(document, result, traces,            \
                                          default_dialect)                     \
  std::vector<                                                                 \
      std::tuple<sourcemeta::core::Pointer, std::string, std::string,          \
                 sourcemeta::blaze::SchemaTransformRule::Result, bool>>        \
      traces;                                                                  \
  sourcemeta::blaze::SchemaTransformer bundle;                                 \
  sourcemeta::blaze::add(bundle, sourcemeta::blaze::AlterSchemaMode::Linter);  \
  const auto result = bundle.apply(                                            \
      document, sourcemeta::core::schema_walker, alterschema_test_resolver,    \
      [&traces](const auto &pointer, const auto &name, const auto &message,    \
                const auto &outcome, const auto &fixable) {                    \
        traces.emplace_back(pointer, name, message, outcome, fixable);         \
      },                                                                       \
      (default_dialect));

#endif
