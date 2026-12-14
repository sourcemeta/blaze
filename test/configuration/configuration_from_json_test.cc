#include <sourcemeta/blaze/configuration.h>
#include <sourcemeta/core/json.h>
#include <sourcemeta/core/test.h>
#include <sourcemeta/core/uri.h>

#define EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(                            \
    input, base, expected_message, expected_location)                          \
  try {                                                                        \
    [[maybe_unused]] const auto result{                                        \
        sourcemeta::blaze::Configuration::from_json((input), (base))};         \
    FAIL();                                                                    \
  } catch (const sourcemeta::blaze::ConfigurationParseError &error) {          \
    EXPECT_STREQ(error.what(), (expected_message));                            \
    EXPECT_EQ(sourcemeta::core::to_string(error.location()),                   \
              (expected_location));                                            \
  } catch (...) {                                                              \
    FAIL();                                                                    \
  }

TEST(valid_1) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": "Sourcemeta",
    "description": "The JSON Schema company",
    "email": "hello@sourcemeta.com",
    "github": "sourcemeta",
    "website": "https://www.sourcemeta.com",
    "baseUri": "https://schemas.sourcemeta.com",
    "path": "./schemas",
    "defaultDialect": "http://json-schema.org/draft-07/schema#",
    "resolve": {
      "https://other.com/single.json": "../single.json"
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.title.has_value());
  EXPECT_EQ(manifest.title.value(), "Sourcemeta");
  EXPECT_TRUE(manifest.description.has_value());
  EXPECT_EQ(manifest.description.value(), "The JSON Schema company");
  EXPECT_TRUE(manifest.email.has_value());
  EXPECT_EQ(manifest.email.value(), "hello@sourcemeta.com");
  EXPECT_TRUE(manifest.github.has_value());
  EXPECT_EQ(manifest.github.value(), "sourcemeta");
  EXPECT_TRUE(manifest.website.has_value());
  EXPECT_EQ(manifest.website.value(), "https://www.sourcemeta.com");
  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::path{TEST_DIRECTORY} / "schemas");
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.base, "https://schemas.sourcemeta.com/");
  EXPECT_TRUE(manifest.default_dialect.has_value());
  EXPECT_EQ(manifest.default_dialect.value(),
            "http://json-schema.org/draft-07/schema#");
  EXPECT_EQ(manifest.resolve.size(), 1);
  EXPECT_TRUE(manifest.resolve.contains("https://other.com/single.json"));
  EXPECT_EQ(manifest.resolve.at("https://other.com/single.json"),
            "../single.json");
  EXPECT_EQ(manifest.extra.size(), 0);
}

TEST(valid_2) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./schemas"
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_FALSE(manifest.title.has_value());
  EXPECT_FALSE(manifest.description.has_value());
  EXPECT_FALSE(manifest.email.has_value());
  EXPECT_FALSE(manifest.github.has_value());
  EXPECT_FALSE(manifest.website.has_value());
  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::path{TEST_DIRECTORY} / "schemas");
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(
      manifest.base,
      sourcemeta::core::URI::from_path(manifest.absolute_path).recompose());
  EXPECT_FALSE(manifest.default_dialect.has_value());
  EXPECT_EQ(manifest.extension.size(), 3);
  EXPECT_TRUE(manifest.extension.contains(".json"));
  EXPECT_TRUE(manifest.extension.contains(".yml"));
  EXPECT_TRUE(manifest.extension.contains(".yaml"));
  EXPECT_EQ(manifest.resolve.size(), 0);
  EXPECT_EQ(manifest.extra.size(), 0);
}

TEST(valid_3) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "/foo/bar/schemas"
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_FALSE(manifest.title.has_value());
  EXPECT_FALSE(manifest.description.has_value());
  EXPECT_FALSE(manifest.email.has_value());
  EXPECT_FALSE(manifest.github.has_value());
  EXPECT_FALSE(manifest.website.has_value());
  EXPECT_TRUE(manifest.absolute_path.is_absolute());
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(
      manifest.base,
      sourcemeta::core::URI::from_path(manifest.absolute_path).recompose());
  EXPECT_FALSE(manifest.default_dialect.has_value());
  EXPECT_EQ(manifest.resolve.size(), 0);
  EXPECT_EQ(manifest.extra.size(), 0);
}

TEST(valid_4) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "/foo/bar/schemas",
    "x-foo": "bar"
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_FALSE(manifest.title.has_value());
  EXPECT_FALSE(manifest.description.has_value());
  EXPECT_FALSE(manifest.email.has_value());
  EXPECT_FALSE(manifest.github.has_value());
  EXPECT_FALSE(manifest.website.has_value());
  EXPECT_TRUE(manifest.absolute_path.is_absolute());
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(
      manifest.base,
      sourcemeta::core::URI::from_path(manifest.absolute_path).recompose());
  EXPECT_FALSE(manifest.default_dialect.has_value());
  EXPECT_EQ(manifest.resolve.size(), 0);
  EXPECT_EQ(manifest.extra.size(), 1);
  EXPECT_TRUE(manifest.extra.defines("x-foo"));
  EXPECT_TRUE(manifest.extra.at("x-foo").is_string());
  EXPECT_EQ(manifest.extra.at("x-foo").to_string(), "bar");
}

TEST(valid_without_path) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": "Test Project"
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.title.has_value());
  EXPECT_EQ(manifest.title.value(), "Test Project");
  EXPECT_FALSE(manifest.description.has_value());
  EXPECT_FALSE(manifest.email.has_value());
  EXPECT_FALSE(manifest.github.has_value());
  EXPECT_FALSE(manifest.website.has_value());
  EXPECT_EQ(manifest.absolute_path, TEST_DIRECTORY);
  EXPECT_FALSE(manifest.absolute_path_explicit);
  EXPECT_EQ(
      manifest.base,
      sourcemeta::core::URI::from_path(manifest.absolute_path).recompose());
  EXPECT_FALSE(manifest.default_dialect.has_value());
  EXPECT_EQ(manifest.extension.size(), 3);
  EXPECT_TRUE(manifest.extension.contains(".json"));
  EXPECT_TRUE(manifest.extension.contains(".yml"));
  EXPECT_TRUE(manifest.extension.contains(".yaml"));
  EXPECT_EQ(manifest.resolve.size(), 0);
  EXPECT_EQ(manifest.extra.size(), 0);
}

TEST(valid_extension_with_leading_dot) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "extension": [ ".json", ".schema" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.extension.size(), 2);
  EXPECT_TRUE(manifest.extension.contains(".json"));
  EXPECT_TRUE(manifest.extension.contains(".schema"));
}

TEST(valid_extension_without_leading_dot) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "extension": [ "json", "schema" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.extension.size(), 2);
  EXPECT_TRUE(manifest.extension.contains(".json"));
  EXPECT_TRUE(manifest.extension.contains(".schema"));
}

TEST(invalid_1) {
  const auto input{sourcemeta::core::parse_json("[]")};
  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The configuration must be an object", "");
}

TEST(invalid_2) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The title property must be a string", "/title");
}

TEST(invalid_3) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "description": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The description property must be a string",
      "/description");
}

TEST(invalid_4) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "email": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The email property must be a string", "/email");
}

TEST(invalid_5) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "github": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The github property must be a string", "/github");
}

TEST(invalid_6) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "website": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The website property must be a string",
      "/website");
}

TEST(invalid_7) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The path property must be a string", "/path");
}

TEST(invalid_8) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "baseUri": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The baseUri property must be a string",
      "/baseUri");
}

TEST(invalid_9) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "defaultDialect": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The defaultDialect property must be a string",
      "/defaultDialect");
}

TEST(invalid_10) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The resolve property must be an object",
      "/resolve");
}

TEST(invalid_11) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "foo": 1
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The values in the resolve object must be strings",
      "/resolve/foo");
}

TEST(invalid_12) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "baseUri": "%"
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The baseUri property must represent a valid URI",
      "/baseUri");
}

TEST(invalid_13) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "baseUri": "relative"
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The baseUri property must be an absolute URI",
      "/baseUri");
}

TEST(invalid_14) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "foo": "%"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the resolve object must represent valid URIs",
      "/resolve/foo");
}

TEST(resolve_key_invalid_uri) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "%": "../single.json"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The keys in the resolve object must represent valid URIs", "/resolve/%");
}

TEST(resolve_keys_denoting_the_same_uri_report_the_second_as_written) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "https://example.com/single.json": "../first.json",
      "HTTPS://Example.com:443/single.json": "../second.json"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "Two keys in the resolve object denote the same URI",
      "/resolve/HTTPS:~1~1Example.com:443~1single.json");
}

TEST(resolve_keys_denoting_the_same_uri_report_the_third_as_written) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "https://example.com/other.json": "../other.json",
      "https://example.com/single.json": "../first.json",
      "HTTPS://Example.com:443/single.json": "../second.json"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "Two keys in the resolve object denote the same URI",
      "/resolve/HTTPS:~1~1Example.com:443~1single.json");
}

TEST(
    resolve_keys_denoting_the_same_uri_report_the_second_when_the_first_is_non_canonical) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "HTTPS://Example.com:443/single.json": "../first.json",
      "https://example.com/single.json": "../second.json"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "Two keys in the resolve object denote the same URI",
      "/resolve/https:~1~1example.com~1single.json");
}

TEST(resolve_key_non_canonical) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "HTTPS://Example.com:443/single.json": "../single.json"
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.resolve.size(), 1);
  EXPECT_TRUE(manifest.resolve.contains("https://example.com/single.json"));
  EXPECT_EQ(manifest.resolve.at("https://example.com/single.json"),
            "../single.json");
}

TEST(valid_extension_string_with_leading_dot) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "extension": ".schema"
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.extension.size(), 1);
  EXPECT_TRUE(manifest.extension.contains(".schema"));
}

TEST(valid_extension_string_without_leading_dot) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "extension": "schema"
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.extension.size(), 1);
  EXPECT_TRUE(manifest.extension.contains(".schema"));
}

TEST(invalid_15) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "extension": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The extension property must be a string or an array", "/extension");
}

TEST(invalid_16) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "extension": [ "json", 1 ]
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the extension array must be strings", "/extension/1");
}

// For backwards compatibility when we add new fields
TEST(unknown_field_ignored) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": "Test Project",
    "unknown": 1
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.title.has_value());
  EXPECT_EQ(manifest.title.value(), "Test Project");
  EXPECT_FALSE(manifest.description.has_value());
  EXPECT_FALSE(manifest.email.has_value());
  EXPECT_FALSE(manifest.github.has_value());
  EXPECT_FALSE(manifest.website.has_value());
  EXPECT_EQ(manifest.absolute_path, TEST_DIRECTORY);
  EXPECT_FALSE(manifest.absolute_path_explicit);
  EXPECT_EQ(
      manifest.base,
      sourcemeta::core::URI::from_path(manifest.absolute_path).recompose());
  EXPECT_FALSE(manifest.default_dialect.has_value());
  EXPECT_EQ(manifest.resolve.size(), 0);
  EXPECT_EQ(manifest.extra.size(), 0);
}

TEST(dependencies_empty) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": {}
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.dependencies.size(), 0);
}

TEST(dependencies_single) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json"
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.dependencies.size(), 1);
  EXPECT_TRUE(manifest.dependencies.contains(
      "https://json-schema.org/draft/2020-12/schema"));
  EXPECT_EQ(
      manifest.dependencies.at("https://json-schema.org/draft/2020-12/schema"),
      std::filesystem::path{TEST_DIRECTORY} / "vendor" / "2020-12.json");
}

TEST(dependencies_multiple) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json",
      "https://example.com/common.json": "./vendor/common.json"
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.dependencies.size(), 2);
  EXPECT_TRUE(manifest.dependencies.contains(
      "https://json-schema.org/draft/2020-12/schema"));
  EXPECT_EQ(
      manifest.dependencies.at("https://json-schema.org/draft/2020-12/schema"),
      std::filesystem::path{TEST_DIRECTORY} / "vendor" / "2020-12.json");
  EXPECT_TRUE(
      manifest.dependencies.contains("https://example.com/common.json"));
  EXPECT_EQ(manifest.dependencies.at("https://example.com/common.json"),
            std::filesystem::path{TEST_DIRECTORY} / "vendor" / "common.json");
}

TEST(dependencies_resolved_from_config_location) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./foo/bar",
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json"
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "foo" / "bar"));
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.dependencies.size(), 1);
  EXPECT_TRUE(manifest.dependencies.contains(
      "https://json-schema.org/draft/2020-12/schema"));
  EXPECT_EQ(
      manifest.dependencies.at("https://json-schema.org/draft/2020-12/schema"),
      std::filesystem::path{TEST_DIRECTORY} / "vendor" / "2020-12.json");
}

TEST(dependencies_not_object) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": []
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The dependencies property must be an object",
      "/dependencies");
}

TEST(dependencies_value_not_string) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": {
      "https://example.com/schema.json": 123
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the dependencies object must be strings",
      "/dependencies/https:~1~1example.com~1schema.json");
}

TEST(dependencies_duplicate_paths) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": {
      "https://example.com/first.json": "./vendor/schema.json",
      "https://example.com/second.json": "./vendor/schema.json"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "Multiple dependencies cannot point to the same path",
      "/dependencies/https:~1~1example.com~1first.json");
}

TEST(dependencies_invalid_uri_key) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "dependencies": {
      "%": "./vendor/schema.json"
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(input, TEST_DIRECTORY,
                                             "The dependency URI is not valid",
                                             "/dependencies/%");
}

TEST(dependencies_with_resolve) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "resolve": {
      "https://internal.corp/foo.json": "./local/foo.json"
    },
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json"
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.resolve.size(), 1);
  EXPECT_TRUE(manifest.resolve.contains("https://internal.corp/foo.json"));
  EXPECT_EQ(manifest.resolve.at("https://internal.corp/foo.json"),
            "local/foo.json");
  EXPECT_EQ(manifest.dependencies.size(), 1);
  EXPECT_TRUE(manifest.dependencies.contains(
      "https://json-schema.org/draft/2020-12/schema"));
  EXPECT_EQ(
      manifest.dependencies.at("https://json-schema.org/draft/2020-12/schema"),
      std::filesystem::path{TEST_DIRECTORY} / "vendor" / "2020-12.json");
}

TEST(lint_empty_object) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {}
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_TRUE(manifest.lint.exclude.empty());
}

TEST(lint_rules_empty) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
}

TEST(lint_rules_single) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ "./rules/my-rule.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_multiple) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ "./rules/a.json", "./rules/b.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 2);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_TRUE(manifest.lint.rules[1].path.is_absolute());
  EXPECT_EQ(manifest.lint.rules[0].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "a.json"));
  EXPECT_EQ(manifest.lint.rules[1].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "b.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
  EXPECT_FALSE(manifest.lint.rules[1].top_level);
}

TEST(lint_rules_absolute_path) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ "/absolute/path/rule.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "/absolute/path/rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_with_other_fields) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": "Test",
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json"
    },
    "lint": { "rules": [ "./rules/my-rule.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.title.has_value());
  EXPECT_EQ(manifest.title.value(), "Test");
  EXPECT_EQ(manifest.dependencies.size(), 1);
  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_resolved_from_config_location) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./foo/bar",
    "lint": { "rules": [ "./rules/my-rule.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "foo" / "bar"));
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_multiple_resolved_from_config_location) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./foo/bar",
    "lint": { "rules": [ "./rules/a.json", "./rules/b.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "foo" / "bar"));
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.lint.rules.size(), 2);
  EXPECT_EQ(manifest.lint.rules[0].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "a.json"));
  EXPECT_EQ(manifest.lint.rules[1].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "b.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
  EXPECT_FALSE(manifest.lint.rules[1].top_level);
}

TEST(lint_not_object) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint property must be an object", "/lint");
}

TEST(lint_rules_not_array) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": 1 }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint rules property must be an array",
      "/lint/rules");
}

TEST(lint_rules_element_not_string) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ 1 ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint rules array must be strings or objects",
      "/lint/rules/0");
}

TEST(lint_rules_mixed_types) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ "./a.json", 2 ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint rules array must be strings or objects",
      "/lint/rules/1");
}

TEST(lint_rules_object_with_path_only) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ { "path": "./rules/my-rule.json" } ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_object_with_top_level_true) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ { "path": "./rules/my-rule.json", "topLevel": true } ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_TRUE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_object_with_top_level_false) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ { "path": "./rules/my-rule.json", "topLevel": false } ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_object_absolute_path) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ { "path": "/absolute/path/rule.json", "topLevel": true } ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "/absolute/path/rule.json"));
  EXPECT_TRUE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_mixed_string_and_object) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [
        "./rules/a.json",
        { "path": "./rules/b.json", "topLevel": true },
        { "path": "./rules/c.json" }
      ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 3);
  EXPECT_EQ(manifest.lint.rules[0].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "a.json"));
  EXPECT_EQ(manifest.lint.rules[1].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "b.json"));
  EXPECT_EQ(manifest.lint.rules[2].path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "rules" / "c.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
  EXPECT_TRUE(manifest.lint.rules[1].top_level);
  EXPECT_FALSE(manifest.lint.rules[2].top_level);
}

TEST(lint_rules_object_unknown_properties_ignored) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [
        { "path": "./rules/my-rule.json", "topLevel": true, "foo": "bar" }
      ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_TRUE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_object_resolved_from_config_location) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./foo/bar",
    "lint": {
      "rules": [ { "path": "./rules/my-rule.json", "topLevel": true } ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "foo" / "bar"));
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_TRUE(manifest.lint.rules[0].top_level);
}

TEST(lint_rules_element_null) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ null ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint rules array must be strings or objects",
      "/lint/rules/0");
}

TEST(lint_rules_element_array) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ [ "./rules/my-rule.json" ] ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint rules array must be strings or objects",
      "/lint/rules/0");
}

TEST(lint_rules_object_missing_path) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ { "topLevel": true } ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint rule path property must be a string",
      "/lint/rules/0/path");
}

TEST(lint_rules_object_path_not_string) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ { "path": 1 } ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint rule path property must be a string",
      "/lint/rules/0/path");
}

TEST(lint_rules_object_top_level_not_boolean) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ { "path": "./rules/my-rule.json", "topLevel": 1 } ]
    }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The lint rule topLevel property must be a boolean",
      "/lint/rules/0/topLevel");
}

TEST(lint_rules_object_missing_path_second_entry) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "rules": [ "./rules/a.json", { "topLevel": true } ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint rule path property must be a string",
      "/lint/rules/1/path");
}

TEST(lint_exclude_empty) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_TRUE(manifest.lint.exclude.empty());
}

TEST(lint_exclude_single) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ "enum_to_const" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_EQ(manifest.lint.exclude.size(), 1);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
}

TEST(lint_exclude_multiple) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "exclude": [ "enum_to_const", "top_level_title", "const_not_in_enum" ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_EQ(manifest.lint.exclude.size(), 3);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
  EXPECT_TRUE(manifest.lint.exclude.contains("top_level_title"));
  EXPECT_TRUE(manifest.lint.exclude.contains("const_not_in_enum"));
}

TEST(lint_exclude_duplicates_collapse) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "exclude": [
        "enum_to_const",
        "top_level_title",
        "enum_to_const",
        "enum_to_const"
      ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_EQ(manifest.lint.exclude.size(), 2);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
  EXPECT_TRUE(manifest.lint.exclude.contains("top_level_title"));
}

TEST(lint_exclude_unknown_rule_name) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ "this_rule_does_not_exist" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_EQ(manifest.lint.exclude.size(), 1);
  EXPECT_TRUE(manifest.lint.exclude.contains("this_rule_does_not_exist"));
}

TEST(lint_exclude_case_sensitive) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ "enum_to_const", "Enum_To_Const" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_EQ(manifest.lint.exclude.size(), 2);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
  EXPECT_TRUE(manifest.lint.exclude.contains("Enum_To_Const"));
}

TEST(lint_exclude_with_rules) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ "./rules/my-rule.json" ],
      "exclude": [ "enum_to_const" ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
  EXPECT_EQ(manifest.lint.exclude.size(), 1);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
}

TEST(lint_exclude_name_matching_custom_rule) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ "./rules/enum_to_const.json" ],
      "exclude": [ "enum_to_const" ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "enum_to_const.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
  EXPECT_EQ(manifest.lint.exclude.size(), 1);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
}

TEST(lint_exclude_name_matching_custom_rule_path) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": {
      "rules": [ "./rules/my-rule.json" ],
      "exclude": [ "./rules/my-rule.json" ]
    }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.lint.rules.size(), 1);
  EXPECT_TRUE(manifest.lint.rules[0].path.is_absolute());
  EXPECT_EQ(
      manifest.lint.rules[0].path,
      std::filesystem::weakly_canonical(std::filesystem::path{TEST_DIRECTORY} /
                                        "rules" / "my-rule.json"));
  EXPECT_FALSE(manifest.lint.rules[0].top_level);
  EXPECT_EQ(manifest.lint.exclude.size(), 1);
  EXPECT_TRUE(manifest.lint.exclude.contains("./rules/my-rule.json"));
}

TEST(lint_exclude_with_other_fields) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": "Test",
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json"
    },
    "lint": { "exclude": [ "enum_to_const" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.title.has_value());
  EXPECT_EQ(manifest.title.value(), "Test");
  EXPECT_EQ(manifest.dependencies.size(), 1);
  EXPECT_TRUE(manifest.lint.rules.empty());
  EXPECT_EQ(manifest.lint.exclude.size(), 1);
  EXPECT_TRUE(manifest.lint.exclude.contains("enum_to_const"));
}

TEST(lint_exclude_not_array) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": 1 }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint exclude property must be an array",
      "/lint/exclude");
}

TEST(lint_exclude_string) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": "enum_to_const" }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The lint exclude property must be an array",
      "/lint/exclude");
}

TEST(lint_exclude_element_not_string) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ 1 ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint exclude array must be strings",
      "/lint/exclude/0");
}

TEST(lint_exclude_element_null) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ null ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint exclude array must be strings",
      "/lint/exclude/0");
}

TEST(lint_exclude_element_object) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ { "name": "enum_to_const" } ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint exclude array must be strings",
      "/lint/exclude/0");
}

TEST(lint_exclude_element_array) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ [ "enum_to_const" ] ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint exclude array must be strings",
      "/lint/exclude/0");
}

TEST(lint_exclude_mixed_types) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "lint": { "exclude": [ "enum_to_const", 2 ] }
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY,
      "The values in the lint exclude array must be strings",
      "/lint/exclude/1");
}

TEST(ignore_empty) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": []
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.ignore.empty());
}

TEST(ignore_single) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": [ "./vendor" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.ignore.size(), 1);
  EXPECT_TRUE(manifest.ignore[0].is_absolute());
  EXPECT_EQ(manifest.ignore[0],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "vendor"));
}

TEST(ignore_multiple) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": [ "./vendor", "./build" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.ignore.size(), 2);
  EXPECT_TRUE(manifest.ignore[0].is_absolute());
  EXPECT_TRUE(manifest.ignore[1].is_absolute());
  EXPECT_EQ(manifest.ignore[0],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "vendor"));
  EXPECT_EQ(manifest.ignore[1],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "build"));
}

TEST(ignore_absolute_path) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": [ "/absolute/path/vendor" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.ignore.size(), 1);
  EXPECT_TRUE(manifest.ignore[0].is_absolute());
  EXPECT_EQ(manifest.ignore[0], std::filesystem::weakly_canonical(
                                    std::filesystem::path{TEST_DIRECTORY} /
                                    "/absolute/path/vendor"));
}

TEST(ignore_with_other_fields) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "title": "Test",
    "dependencies": {
      "https://json-schema.org/draft/2020-12/schema": "./vendor/2020-12.json"
    },
    "ignore": [ "./vendor" ],
    "lint": { "rules": [ "./rules/my-rule.json" ] }
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_TRUE(manifest.title.has_value());
  EXPECT_EQ(manifest.title.value(), "Test");
  EXPECT_EQ(manifest.dependencies.size(), 1);
  EXPECT_EQ(manifest.ignore.size(), 1);
  EXPECT_EQ(manifest.ignore[0],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "vendor"));
  EXPECT_EQ(manifest.lint.rules.size(), 1);
}

TEST(ignore_resolved_from_config_location) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./foo/bar",
    "ignore": [ "./vendor" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "foo" / "bar"));
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.ignore.size(), 1);
  EXPECT_TRUE(manifest.ignore[0].is_absolute());
  EXPECT_EQ(manifest.ignore[0],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "vendor"));
}

TEST(ignore_multiple_resolved_from_config_location) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "path": "./foo/bar",
    "ignore": [ "./vendor", "./build" ]
  })JSON")};

  const auto manifest{
      sourcemeta::blaze::Configuration::from_json(input, TEST_DIRECTORY)};

  EXPECT_EQ(manifest.absolute_path,
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "foo" / "bar"));
  EXPECT_TRUE(manifest.absolute_path_explicit);
  EXPECT_EQ(manifest.ignore.size(), 2);
  EXPECT_EQ(manifest.ignore[0],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "vendor"));
  EXPECT_EQ(manifest.ignore[1],
            std::filesystem::weakly_canonical(
                std::filesystem::path{TEST_DIRECTORY} / "build"));
}

TEST(ignore_not_array) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": 1
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The ignore property must be an array", "/ignore");
}

TEST(ignore_element_not_string) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": [ 1 ]
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The values in the ignore array must be strings",
      "/ignore/0");
}

TEST(ignore_mixed_types) {
  const auto input{sourcemeta::core::parse_json(R"JSON({
    "ignore": [ "./vendor", 2 ]
  })JSON")};

  EXPECT_CONFIGURATION_FROM_JSON_PARSE_ERROR(
      input, TEST_DIRECTORY, "The values in the ignore array must be strings",
      "/ignore/1");
}
