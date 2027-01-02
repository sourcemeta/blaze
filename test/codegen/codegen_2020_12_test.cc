#include <sourcemeta/blaze/codegen.h>
#include <sourcemeta/core/test.h>

#include "codegen_test_utils.h"

TEST(test_1) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(default_dialect_parameter) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "type": "string"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler,
      "https://json-schema.org/draft/2020-12/schema")};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(test_2) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": {
        "type": "string"
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/foo", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "foo");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first, "foo");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/foo");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(test_3) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "integer"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(test_4) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "number"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Number, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(test_5) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "integer",
    "minimum": 0,
    "maximum": 100,
    "multipleOf": 5
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(test_6) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "number",
    "exclusiveMinimum": 0,
    "exclusiveMaximum": 1.5,
    "multipleOf": 0.1
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Number, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(enum_null) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "enum": [ null ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Null, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(enum_boolean_true_false) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "enum": [ true, false ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Boolean, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(enum_boolean_false_true) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "enum": [ false, true ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Boolean, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(enum_string_values) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "enum": [ "foo", "bar", "baz" ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIREnumeration>(result.at(1)));
  EXPECT_AS_STRING(std::get<CodegenIREnumeration>(result.at(1)).pointer,
                   "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIREnumeration>(result.at(1)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIREnumeration>(result.at(1)).values.size(), 3);
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(1)).values.at(0).to_string(),
      "foo");
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(1)).values.at(1).to_string(),
      "bar");
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(1)).values.at(2).to_string(),
      "baz");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(const_null) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "const": null
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Null, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(const_string) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "const": "hello"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIREnumeration>(result.at(1)));
  EXPECT_AS_STRING(std::get<CodegenIREnumeration>(result.at(1)).pointer,
                   "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIREnumeration>(result.at(1)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIREnumeration>(result.at(1)).values.size(), 1);
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(1)).values.at(0).to_string(),
      "hello");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(const_integer) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "const": 42
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIREnumeration>(result.at(1)));
  EXPECT_AS_STRING(std::get<CodegenIREnumeration>(result.at(1)).pointer,
                   "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIREnumeration>(result.at(1)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIREnumeration>(result.at(1)).values.size(), 1);
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(1)).values.at(0).to_integer(),
      42);

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(const_boolean_true) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "const": true
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIREnumeration>(result.at(1)));
  EXPECT_AS_STRING(std::get<CodegenIREnumeration>(result.at(1)).pointer,
                   "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIREnumeration>(result.at(1)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIREnumeration>(result.at(1)).values.size(), 1);
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(1)).values.at(0).to_boolean(),
      true);

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(object_type_only) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 5);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_ANY(result, 1, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(1)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(3)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(3)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(3)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol);
}

TEST(object_empty_properties) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {}
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 5);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_ANY(result, 1, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(1)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(3)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(3)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(3)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol);
}

TEST(object_with_additional_properties) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": { "type": "string" }
    },
    "additionalProperties": { "type": "integer" }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_SCALAR(result, 2, Integer, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/foo", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "foo");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first, "foo");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/foo");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<CodegenIRType>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_AS_STRING(std::get<CodegenIRType>(
                       std::get<CodegenIRObject>(result.at(5)).additional)
                       .pointer,
                   "/$defs/0/additionalProperties");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(object_with_impossible_property) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": false
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_IMPOSSIBLE(result, 1, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/foo", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "foo");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first, "foo");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/foo");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(object_with_impossible_additional_properties) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "foo": { "type": "string" }
    },
    "additionalProperties": false
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_IMPOSSIBLE(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/foo", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "foo");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first, "foo");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/foo");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(array_with_items) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "items": { "type": "string" }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 5);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/items", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "items");

  EXPECT_IR_ARRAY(result, 3, "/$defs/0", "/$defs/0/items");
  EXPECT_SYMBOL(std::get<CodegenIRArray>(result.at(3)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol);
}

TEST(array_nested_in_object) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "tags": {
        "type": "array",
        "items": { "type": "string" }
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/2/items", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "2",
                "items");

  EXPECT_IR_ARRAY(result, 3, "/$defs/2", "/$defs/2/items");
  EXPECT_SYMBOL(std::get<CodegenIRArray>(result.at(3)).symbol, "2");

  EXPECT_IR_ANY(result, 4, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(4)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/properties/tags", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0", "tags");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(7)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(7)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).members.at(0).first,
            "tags");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(7)).members.at(0).second.pointer,
      "/$defs/0/properties/tags");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(7)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(7)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(tuple_with_prefix_items) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "prefixItems": [
      { "type": "string" },
      { "type": "integer" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_ANY(result, 3, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(3)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/prefixItems/1", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/prefixItems/0", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0", "0");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/items", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0",
                "items");

  EXPECT_TRUE(std::holds_alternative<CodegenIRTuple>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(7)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRTuple>(result.at(7)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRTuple>(result.at(7)).items.size(), 2);
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(7)).items.at(0).pointer,
                   "/$defs/0/prefixItems/0");
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(7)).items.at(1).pointer,
                   "/$defs/0/prefixItems/1");
  EXPECT_TRUE(std::get<CodegenIRTuple>(result.at(7)).additional.has_value());
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(7)).additional->pointer,
                   "/$defs/0/items");

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(tuple_with_prefix_items_and_items) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "prefixItems": [
      { "type": "string" }
    ],
    "items": { "type": "boolean" }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, Boolean, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/prefixItems/0", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "0");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/items", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "items");

  EXPECT_TRUE(std::holds_alternative<CodegenIRTuple>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRTuple>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRTuple>(result.at(5)).items.size(), 1);
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(5)).items.at(0).pointer,
                   "/$defs/0/prefixItems/0");
  EXPECT_TRUE(std::get<CodegenIRTuple>(result.at(5)).additional.has_value());
  EXPECT_AS_STRING(std::get<CodegenIRTuple>(result.at(5)).additional->pointer,
                   "/$defs/0/items");

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(anyof_two_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "anyOf": [
      { "type": "string" },
      { "type": "integer" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_SCALAR(result, 2, String, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/anyOf/1", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/anyOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIRUnion>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRUnion>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRUnion>(result.at(5)).values.size(), 2);
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(5)).values.at(0).pointer,
                   "/$defs/0/anyOf/0");
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(5)).values.at(1).pointer,
                   "/$defs/0/anyOf/1");

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(anyof_three_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "anyOf": [
      { "type": "string" },
      { "type": "integer" },
      { "type": "boolean" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Boolean, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_SCALAR(result, 3, String, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(3)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/anyOf/2", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "2");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/anyOf/1", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/anyOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0", "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIRUnion>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRUnion>(result.at(7)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRUnion>(result.at(7)).values.size(), 3);
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).values.at(0).pointer,
                   "/$defs/0/anyOf/0");
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).values.at(1).pointer,
                   "/$defs/0/anyOf/1");
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).values.at(2).pointer,
                   "/$defs/0/anyOf/2");

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(oneof_two_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "oneOf": [
      { "type": "string" },
      { "type": "integer" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  // Note: The canonicalizer transforms oneOf to anyOf
  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_SCALAR(result, 2, String, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/anyOf/1", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/anyOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIRUnion>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRUnion>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRUnion>(result.at(5)).values.size(), 2);
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(5)).values.at(0).pointer,
                   "/$defs/0/anyOf/0");
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(5)).values.at(1).pointer,
                   "/$defs/0/anyOf/1");

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(oneof_three_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "oneOf": [
      { "type": "string" },
      { "type": "integer" },
      { "type": "boolean" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  // Note: The canonicalizer transforms oneOf to anyOf
  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Boolean, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_SCALAR(result, 3, String, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(3)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/anyOf/2", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "2");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/anyOf/1", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/anyOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0", "0");

  EXPECT_TRUE(std::holds_alternative<CodegenIRUnion>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRUnion>(result.at(7)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRUnion>(result.at(7)).values.size(), 3);
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).values.at(0).pointer,
                   "/$defs/0/anyOf/0");
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).values.at(1).pointer,
                   "/$defs/0/anyOf/1");
  EXPECT_AS_STRING(std::get<CodegenIRUnion>(result.at(7)).values.at(2).pointer,
                   "/$defs/0/anyOf/2");

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(ref_recursive_to_root) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "child": { "$ref": "#" }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 6);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_ANY(result, 1, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(1)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/properties/child", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "child");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first,
            "child");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/0/properties/child");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 5, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol);
}

TEST(nested_object_with_required_property) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "nested": {
        "type": "object",
        "properties": {
          "name": { "type": "string" }
        },
        "required": [ "name" ]
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 10);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/2/properties/name", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "2", "name");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/2/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "2",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "2");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/2/properties/name");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_ANY(result, 5, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(5)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/properties/nested", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0",
                "nested");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(8)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(8)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(8)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.at(0).first,
            "nested");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.pointer,
      "/$defs/0/properties/nested");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 9, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(9)).symbol);
}

TEST(array_without_items) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "minItems": 0
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  // Note: The canonicalizer now adds `items: true` for arrays without items
  EXPECT_EQ(result.size(), 5);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_ANY(result, 1, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(1)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/items", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "items");

  EXPECT_IR_ARRAY(result, 3, "/$defs/0", "/$defs/0/items");
  EXPECT_SYMBOL(std::get<CodegenIRArray>(result.at(3)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol);
}

TEST(object_with_additional_properties_true) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "type": "string" }
    },
    "additionalProperties": true
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  // Note: The canonicalizer now keeps additionalProperties: true as
  // CodegenIRAny instead of expanding it into a union of all types
  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/name", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "name");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/name");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(object_only_additional_properties) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "additionalProperties": { "type": "boolean" }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 5);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Boolean, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(3)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(3)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(3)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<CodegenIRType>(
      std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_AS_STRING(std::get<CodegenIRType>(
                       std::get<CodegenIRObject>(result.at(3)).additional)
                       .pointer,
                   "/$defs/0/additionalProperties");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol);
}

TEST(embedded_resource_with_nested_id_no_duplicates) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/main",
    "type": "object",
    "required": [ "item" ],
    "properties": {
      "item": { "$ref": "https://example.com/item" }
    },
    "additionalProperties": false,
    "$defs": {
      "Item": {
        "$id": "https://example.com/item",
        "type": "object",
        "required": [ "name" ],
        "properties": {
          "name": { "type": "string" }
        },
        "additionalProperties": false
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 10);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "4");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/3/properties/name", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "3", "name");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/3/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "3",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "3");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/3/properties/name");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_IMPOSSIBLE(result, 5, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(5)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/properties/item", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0", "item");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(8)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(8)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(8)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.at(0).first,
            "item");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.pointer,
      "/$defs/0/properties/item");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 9, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(9)).symbol);
}

TEST(boolean_true_schema) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "anything": true
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 6);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_ANY(result, 1, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(1)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/properties/anything", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "0",
                "anything");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first,
            "anything");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/0/properties/anything");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 5, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol);
}

TEST(boolean_false_schema) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "nothing": false
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_IMPOSSIBLE(result, 1, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/nothing", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0",
                "nothing");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first,
            "nothing");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/nothing");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(object_with_pattern_properties_prefix) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "type": "string" }
    },
    "patternProperties": {
      "^x-": { "type": "string" }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 8);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/name", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "name");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/patternProperties/^x-", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "^x-");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(6)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(6)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(6)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(6)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(6)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(6)).members.at(0).second.pointer,
      "/$defs/0/properties/name");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(6)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(6)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(6)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(6)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(6)).pattern.size(), 1);
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(6)).pattern.at(0).prefix.has_value());
  EXPECT_EQ(
      std::get<CodegenIRObject>(result.at(6)).pattern.at(0).prefix.value(),
      "x-");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(6)).pattern.at(0).pointer,
      "/$defs/0/patternProperties/^x-");

  EXPECT_IR_REFERENCE(result, 7, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol);
}

TEST(object_with_multiple_pattern_properties) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "patternProperties": {
      "^x-": { "type": "string" },
      "^data-": { "type": "integer" }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_ANY(result, 3, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(3)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/patternProperties/^x-", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "^x-");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/patternProperties/^data-",
                      "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0",
                "^data-");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(7)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(7)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).pattern.size(), 2);
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(0).prefix.has_value());
  EXPECT_EQ(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(0).prefix.value(),
      "x-");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(0).pointer,
      "/$defs/0/patternProperties/^x-");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(1).prefix.has_value());
  EXPECT_EQ(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(1).prefix.value(),
      "data-");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(1).pointer,
      "/$defs/0/patternProperties/^data-");

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(object_with_pattern_properties_and_additional_false) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "name": { "type": "string" }
    },
    "patternProperties": {
      "^x-": { "type": "string" }
    },
    "additionalProperties": false
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 8);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_IMPOSSIBLE(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/name", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "name");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/patternProperties/^x-", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "^x-");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(6)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(6)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(6)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(6)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(6)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(6)).members.at(0).second.pointer,
      "/$defs/0/properties/name");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(6)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(6)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(6)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(6)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(6)).pattern.size(), 1);
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(6)).pattern.at(0).prefix.has_value());
  EXPECT_EQ(
      std::get<CodegenIRObject>(result.at(6)).pattern.at(0).prefix.value(),
      "x-");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(6)).pattern.at(0).pointer,
      "/$defs/0/patternProperties/^x-");

  EXPECT_IR_REFERENCE(result, 7, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol);
}

TEST(object_with_non_prefix_pattern_properties) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "patternProperties": {
      "[a-z]+_id": { "type": "integer" }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/patternProperties/[a-z]+_id",
                      "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0",
                "[a-z]+_id");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 1);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).pattern.at(0).prefix.has_value());
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).pattern.at(0).pointer,
      "/$defs/0/patternProperties/[a-z]+_id");

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(object_with_mixed_prefix_and_non_prefix_patterns) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "patternProperties": {
      "^x-": { "type": "string" },
      "[0-9]+": { "type": "integer" }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, Integer, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_ANY(result, 3, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(3)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/patternProperties/^x-", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "^x-");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/patternProperties/[0-9]+",
                      "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0",
                "[0-9]+");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(7)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(7)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).pattern.size(), 2);
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(0).prefix.has_value());
  EXPECT_EQ(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(0).prefix.value(),
      "x-");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(0).pointer,
      "/$defs/0/patternProperties/^x-");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(1).prefix.has_value());
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(7)).pattern.at(1).pointer,
      "/$defs/0/patternProperties/[0-9]+");

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(dynamic_ref_single_anchor) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "array",
    "items": { "$dynamicRef": "#item" },
    "$defs": {
      "foo": {
        "$dynamicAnchor": "item",
        "type": "string"
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 5);
  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/items", "/$defs/2");
  EXPECT_IR_ARRAY(result, 3, "/$defs/0", "/$defs/0/items");
  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
}

TEST(dynamic_ref_multiple_anchors) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$id": "https://example.com/root",
    "$ref": "list",
    "$defs": {
      "stringItem": {
        "$dynamicAnchor": "item",
        "type": "string"
      },
      "list": {
        "$id": "list",
        "type": "array",
        "items": { "$dynamicRef": "#item" },
        "$defs": {
          "defaultItem": {
            "$dynamicAnchor": "item",
            "type": "number"
          }
        }
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 5);
  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_IR_SCALAR(result, 1, String, "/$defs/2");
  EXPECT_IR_REFERENCE(result, 2, "/$defs/0/items", "/$defs/2");
  EXPECT_IR_ARRAY(result, 3, "/$defs/0", "/$defs/0/items");
  EXPECT_IR_REFERENCE(result, 4, "", "/allOf/0");
}

TEST(dynamic_anchor_on_typed_schema) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$dynamicAnchor": "item",
    "type": "string"
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);
  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_IR_SCALAR(result, 1, String, "/$defs/0");
  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
}

TEST(allof_two_objects) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "allOf": [
      {
        "type": "object",
        "properties": { "name": { "type": "string" } },
        "required": [ "name" ],
        "additionalProperties": false
      },
      {
        "type": "object",
        "properties": { "age": { "type": "integer" } },
        "required": [ "age" ],
        "additionalProperties": false
      }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 14);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "6");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/5/properties/age", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "5", "age");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/5/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "5",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "5");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first, "age");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/5/properties/age");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 5, String, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(5)).symbol, "4");

  EXPECT_IR_IMPOSSIBLE(result, 6, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(6)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/1/properties/name", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "1", "name");

  EXPECT_IR_REFERENCE(result, 8, "/$defs/1/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol, "1",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(9)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(9)).pointer, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(9)).symbol, "1");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.pointer,
      "/$defs/1/properties/name");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(9)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(9)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 10, "/$defs/0/allOf/1", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(10)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 11, "/$defs/0/allOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(11)).symbol, "0", "0");

  EXPECT_IR_INTERSECTION(result, 12, "/$defs/0", 2);
  EXPECT_SYMBOL(std::get<CodegenIRIntersection>(result.at(12)).symbol, "0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(12)).values.at(0).pointer,
      "/$defs/0/allOf/0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(12)).values.at(1).pointer,
      "/$defs/0/allOf/1");

  EXPECT_IR_REFERENCE(result, 13, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(13)).symbol);
}

TEST(allof_ref_and_object) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "allOf": [
      { "$ref": "#/$defs/Base" },
      {
        "type": "object",
        "properties": { "extra": { "type": "string" } },
        "additionalProperties": false
      }
    ],
    "$defs": {
      "Base": {
        "type": "object",
        "properties": { "id": { "type": "integer" } },
        "required": [ "id" ],
        "additionalProperties": false
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 14);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "6");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/5/properties/extra", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "5",
                "extra");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/5/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "5",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "5");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first,
            "extra");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/5/properties/extra");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 5, Integer, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(5)).symbol, "4");

  EXPECT_IR_IMPOSSIBLE(result, 6, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(6)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/1/properties/id", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "1", "id");

  EXPECT_IR_REFERENCE(result, 8, "/$defs/1/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol, "1",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(9)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(9)).pointer, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(9)).symbol, "1");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).members.at(0).first, "id");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.pointer,
      "/$defs/1/properties/id");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(9)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(9)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 10, "/$defs/0/allOf/1", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(10)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 11, "/$defs/0/allOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(11)).symbol, "0", "0");

  EXPECT_IR_INTERSECTION(result, 12, "/$defs/0", 2);
  EXPECT_SYMBOL(std::get<CodegenIRIntersection>(result.at(12)).symbol, "0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(12)).values.at(0).pointer,
      "/$defs/0/allOf/0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(12)).values.at(1).pointer,
      "/$defs/0/allOf/1");

  EXPECT_IR_REFERENCE(result, 13, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(13)).symbol);
}

TEST(allof_single_element) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "allOf": [
      { "type": "string" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  // The canonicalizer inlines allOf with a single element
  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(allof_three_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "allOf": [
      {
        "type": "object",
        "properties": { "a": { "type": "string" } },
        "additionalProperties": false
      },
      {
        "type": "object",
        "properties": { "b": { "type": "integer" } },
        "additionalProperties": false
      },
      {
        "type": "object",
        "properties": { "c": { "type": "number" } },
        "additionalProperties": false
      }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 19);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Number, "/$defs/8");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "8");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/7/properties/c", "/$defs/8");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "7", "c");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/7/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "7",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/7");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "7");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first, "c");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/7/properties/c");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 5, Integer, "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(5)).symbol, "6");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/5/properties/b", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "5", "b");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/5/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "5",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(8)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(8)).pointer, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(8)).symbol, "5");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.at(0).first, "b");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.pointer,
      "/$defs/5/properties/b");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 9, String, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(9)).symbol, "4");

  EXPECT_IR_IMPOSSIBLE(result, 10, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(10)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 11, "/$defs/1/properties/a", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(11)).symbol, "1", "a");

  EXPECT_IR_REFERENCE(result, 12, "/$defs/1/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(12)).symbol, "1",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(13)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(13)).pointer,
                   "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(13)).symbol, "1");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).members.at(0).first, "a");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.pointer,
      "/$defs/1/properties/a");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(13)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(13)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 14, "/$defs/0/allOf/2", "/$defs/7");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(14)).symbol, "0", "2");

  EXPECT_IR_REFERENCE(result, 15, "/$defs/0/allOf/1", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(15)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 16, "/$defs/0/allOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(16)).symbol, "0", "0");

  EXPECT_IR_INTERSECTION(result, 17, "/$defs/0", 3);
  EXPECT_SYMBOL(std::get<CodegenIRIntersection>(result.at(17)).symbol, "0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(17)).values.at(0).pointer,
      "/$defs/0/allOf/0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(17)).values.at(1).pointer,
      "/$defs/0/allOf/1");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(17)).values.at(2).pointer,
      "/$defs/0/allOf/2");

  EXPECT_IR_REFERENCE(result, 18, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(18)).symbol);
}

TEST(allof_with_defs) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "Named": {
        "type": "object",
        "properties": { "name": { "type": "string" } },
        "required": [ "name" ],
        "additionalProperties": false
      },
      "Aged": {
        "type": "object",
        "properties": { "age": { "type": "integer" } },
        "required": [ "age" ],
        "additionalProperties": false
      }
    },
    "allOf": [
      { "$ref": "#/$defs/Named" },
      { "$ref": "#/$defs/Aged" }
    ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 14);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Integer, "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "6");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/5/properties/age", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "5", "age");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/5/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "5",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "5");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first, "age");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/5/properties/age");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 5, String, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(5)).symbol, "4");

  EXPECT_IR_IMPOSSIBLE(result, 6, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(6)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/1/properties/name", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "1", "name");

  EXPECT_IR_REFERENCE(result, 8, "/$defs/1/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol, "1",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(9)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(9)).pointer, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(9)).symbol, "1");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).members.at(0).first,
            "name");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.pointer,
      "/$defs/1/properties/name");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(9)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(9)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(9)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(9)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 10, "/$defs/0/allOf/1", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(10)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 11, "/$defs/0/allOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(11)).symbol, "0", "0");

  EXPECT_IR_INTERSECTION(result, 12, "/$defs/0", 2);
  EXPECT_SYMBOL(std::get<CodegenIRIntersection>(result.at(12)).symbol, "0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(12)).values.at(0).pointer,
      "/$defs/0/allOf/0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(12)).values.at(1).pointer,
      "/$defs/0/allOf/1");

  EXPECT_IR_REFERENCE(result, 13, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(13)).symbol);
}

TEST(if_then_else_distinct_object_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "if": {
      "type": "object",
      "properties": { "kind": { "const": "circle" } },
      "required": [ "kind" ]
    },
    "then": {
      "type": "object",
      "properties": { "radius": { "type": "number" } },
      "required": [ "radius" ]
    },
    "else": {
      "type": "object",
      "properties": { "sides": { "type": "integer" } },
      "required": [ "sides" ]
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 19);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, Number, "/$defs/7");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "7");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/6/properties/radius", "/$defs/7");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "6",
                "radius");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/6/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "6",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(4)).pointer, "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(4)).symbol, "6");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).members.at(0).first,
            "radius");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.pointer,
      "/$defs/6/properties/radius");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(4)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(4)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(4)).pattern.size(), 0);

  EXPECT_TRUE(std::holds_alternative<CodegenIREnumeration>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIREnumeration>(result.at(5)).pointer,
                   "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIREnumeration>(result.at(5)).symbol, "5");
  EXPECT_EQ(std::get<CodegenIREnumeration>(result.at(5)).values.size(), 1);
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(5)).values.at(0).to_string(),
      "circle");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/4/properties/kind", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "4", "kind");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/4/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "4",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(8)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(8)).pointer, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(8)).symbol, "4");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).members.at(0).first,
            "kind");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.pointer,
      "/$defs/4/properties/kind");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(8)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(8)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(8)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 9, Integer, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(9)).symbol, "3");

  EXPECT_IR_ANY(result, 10, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(10)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 11, "/$defs/1/properties/sides", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(11)).symbol, "1",
                "sides");

  EXPECT_IR_REFERENCE(result, 12, "/$defs/1/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(12)).symbol, "1",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(13)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(13)).pointer,
                   "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(13)).symbol, "1");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).members.at(0).first,
            "sides");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.pointer,
      "/$defs/1/properties/sides");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(13)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(13)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 14, "/$defs/0/then", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(14)).symbol, "0",
                "then");

  EXPECT_IR_REFERENCE(result, 15, "/$defs/0/if", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(15)).symbol, "0", "if");

  EXPECT_IR_REFERENCE(result, 16, "/$defs/0/else", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(16)).symbol, "0",
                "else");

  EXPECT_IR_CONDITIONAL(result, 17, "/$defs/0", "/$defs/0/if", "/$defs/0/then",
                        "/$defs/0/else");
  EXPECT_SYMBOL(std::get<CodegenIRConditional>(result.at(17)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 18, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(18)).symbol);
}

TEST(if_then_else_implicit_else) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "if": { "type": "string" },
    "then": { "type": "string", "minLength": 1 }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 9);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "3");

  EXPECT_IR_SCALAR(result, 2, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "2");

  EXPECT_IR_ANY(result, 3, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(3)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/then", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0", "then");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/0/if", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "0", "if");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/0/else", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "0", "else");

  EXPECT_IR_CONDITIONAL(result, 7, "/$defs/0", "/$defs/0/if", "/$defs/0/then",
                        "/$defs/0/else");
  EXPECT_SYMBOL(std::get<CodegenIRConditional>(result.at(7)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 8, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(8)).symbol);
}

TEST(if_then_else_with_type_sibling) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "if": { "type": "string", "maxLength": 10 },
    "then": { "type": "string", "pattern": "^short" },
    "else": { "type": "string", "pattern": "^long" }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 13);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "5");

  EXPECT_IR_SCALAR(result, 2, String, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "4");

  EXPECT_IR_SCALAR(result, 3, String, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(3)).symbol, "3");

  EXPECT_IR_SCALAR(result, 4, String, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(4)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/1/then", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "1", "then");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/1/if", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "1", "if");

  EXPECT_IR_REFERENCE(result, 7, "/$defs/1/else", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(7)).symbol, "1", "else");

  EXPECT_IR_CONDITIONAL(result, 8, "/$defs/1", "/$defs/1/if", "/$defs/1/then",
                        "/$defs/1/else");
  EXPECT_SYMBOL(std::get<CodegenIRConditional>(result.at(8)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 9, "/$defs/0/allOf/1", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(9)).symbol, "0", "1");

  EXPECT_IR_REFERENCE(result, 10, "/$defs/0/allOf/0", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(10)).symbol, "0", "0");

  EXPECT_IR_INTERSECTION(result, 11, "/$defs/0", 2);
  EXPECT_SYMBOL(std::get<CodegenIRIntersection>(result.at(11)).symbol, "0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(11)).values.at(0).pointer,
      "/$defs/0/allOf/0");
  EXPECT_AS_STRING(
      std::get<CodegenIRIntersection>(result.at(11)).values.at(1).pointer,
      "/$defs/0/allOf/1");

  EXPECT_IR_REFERENCE(result, 12, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(12)).symbol);
}

TEST(if_then_else_with_ref_branches) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "$defs": {
      "Circle": {
        "type": "object",
        "properties": { "radius": { "type": "number" } },
        "required": [ "radius" ],
        "additionalProperties": false
      },
      "Square": {
        "type": "object",
        "properties": { "side": { "type": "number" } },
        "required": [ "side" ],
        "additionalProperties": false
      }
    },
    "if": {
      "type": "object",
      "properties": { "kind": { "const": "circle" } },
      "required": [ "kind" ]
    },
    "then": { "$ref": "#/$defs/Circle" },
    "else": { "$ref": "#/$defs/Square" }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 19);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 1, "/$defs/7/properties/radius", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(1)).symbol, "7",
                "radius");

  EXPECT_IR_REFERENCE(result, 2, "/$defs/7/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol, "7",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(3)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(3)).pointer, "/$defs/7");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(3)).symbol, "7");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).members.at(0).first,
            "radius");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(3)).members.at(0).second.pointer,
      "/$defs/7/properties/radius");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(3)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(3)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(3)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(3)).pattern.size(), 0);

  EXPECT_TRUE(std::holds_alternative<CodegenIREnumeration>(result.at(4)));
  EXPECT_AS_STRING(std::get<CodegenIREnumeration>(result.at(4)).pointer,
                   "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIREnumeration>(result.at(4)).symbol, "6");
  EXPECT_EQ(std::get<CodegenIREnumeration>(result.at(4)).values.size(), 1);
  EXPECT_EQ(
      std::get<CodegenIREnumeration>(result.at(4)).values.at(0).to_string(),
      "circle");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/5/properties/kind", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "5", "kind");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/5/additionalProperties", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "5",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(7)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(7)).pointer, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(7)).symbol, "5");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).members.at(0).first,
            "kind");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(7)).members.at(0).second.pointer,
      "/$defs/5/properties/kind");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(7)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(7)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(7)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(7)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 8, Number, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(8)).symbol, "4");

  EXPECT_IR_ANY(result, 9, "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(9)).symbol, "3");

  EXPECT_IR_IMPOSSIBLE(result, 10, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(10)).symbol, "2");

  EXPECT_IR_REFERENCE(result, 11, "/$defs/1/properties/side", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(11)).symbol, "1",
                "side");

  EXPECT_IR_REFERENCE(result, 12, "/$defs/1/additionalProperties", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(12)).symbol, "1",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(13)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(13)).pointer,
                   "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(13)).symbol, "1");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).members.at(0).first,
            "side");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.pointer,
      "/$defs/1/properties/side");
  EXPECT_TRUE(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(13)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(13)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(13)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(13)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 14, "/$defs/0/then", "/$defs/7");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(14)).symbol, "0",
                "then");

  EXPECT_IR_REFERENCE(result, 15, "/$defs/0/if", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(15)).symbol, "0", "if");

  EXPECT_IR_REFERENCE(result, 16, "/$defs/0/else", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(16)).symbol, "0",
                "else");

  EXPECT_IR_CONDITIONAL(result, 17, "/$defs/0", "/$defs/0/if", "/$defs/0/then",
                        "/$defs/0/else");
  EXPECT_SYMBOL(std::get<CodegenIRConditional>(result.at(17)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 18, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(18)).symbol);
}

TEST(if_then_else_nested_in_object_property) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": {
      "value": {
        "if": { "type": "string" },
        "then": { "type": "string", "minLength": 1 },
        "else": { "type": "integer" }
      }
    },
    "additionalProperties": false
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 13);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_SCALAR(result, 1, String, "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(1)).symbol, "6");

  EXPECT_IR_SCALAR(result, 2, String, "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol, "5");

  EXPECT_IR_SCALAR(result, 3, Integer, "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(3)).symbol, "4");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/3/then", "/$defs/6");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "3", "then");

  EXPECT_IR_REFERENCE(result, 5, "/$defs/3/if", "/$defs/5");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(5)).symbol, "3", "if");

  EXPECT_IR_REFERENCE(result, 6, "/$defs/3/else", "/$defs/4");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol, "3", "else");

  EXPECT_IR_CONDITIONAL(result, 7, "/$defs/3", "/$defs/3/if", "/$defs/3/then",
                        "/$defs/3/else");
  EXPECT_SYMBOL(std::get<CodegenIRConditional>(result.at(7)).symbol, "3");

  EXPECT_IR_IMPOSSIBLE(result, 8, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(8)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 9, "/$defs/0/properties/value", "/$defs/3");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(9)).symbol, "0",
                "value");

  EXPECT_IR_REFERENCE(result, 10, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(10)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(11)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(11)).pointer,
                   "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(11)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(11)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(11)).members.at(0).first,
            "value");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(11)).members.at(0).second.pointer,
      "/$defs/0/properties/value");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(11)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(11)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(11)).additional));
  EXPECT_FALSE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(11)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(11)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 12, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(12)).symbol);
}

TEST(embedded_custom_metaschema) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://example.com/meta",
    "$id": "https://example.com/schema",
    "type": "string",
    "$defs": {
      "https://example.com/meta": {
        "$id": "https://example.com/meta",
        "$schema": "https://json-schema.org/draft/2020-12/schema",
        "$vocabulary": {
          "https://json-schema.org/draft/2020-12/vocab/core": true,
          "https://json-schema.org/draft/2020-12/vocab/validation": true
        },
        "type": "object"
      }
    }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_ANY(result, 0,
                "/$defs/https:~1~1example.com~1meta/additionalProperties");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(0)).symbol, "meta",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(1)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(1)).pointer,
                   "/$defs/https:~1~1example.com~1meta");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(1)).symbol, "meta");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(1)).members.size(), 0);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(1)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(1)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(1)).pattern.size(), 0);

  EXPECT_IR_SCALAR(result, 2, String, "");
  EXPECT_SYMBOL(std::get<CodegenIRScalar>(result.at(2)).symbol);
}

TEST(enum_empty) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "enum": []
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_IMPOSSIBLE(result, 1, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}

TEST(enum_empty_nested) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "object",
    "properties": { "foo": { "enum": [] } }
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 7);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_IMPOSSIBLE(result, 1, "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(1)).symbol, "2");

  EXPECT_IR_ANY(result, 2, "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRAny>(result.at(2)).symbol, "1");

  EXPECT_IR_REFERENCE(result, 3, "/$defs/0/properties/foo", "/$defs/2");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(3)).symbol, "0", "foo");

  EXPECT_IR_REFERENCE(result, 4, "/$defs/0/additionalProperties", "/$defs/1");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(4)).symbol, "0",
                "additionalProperties");

  EXPECT_TRUE(std::holds_alternative<CodegenIRObject>(result.at(5)));
  EXPECT_AS_STRING(std::get<CodegenIRObject>(result.at(5)).pointer, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRObject>(result.at(5)).symbol, "0");
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.size(), 1);
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).members.at(0).first, "foo");
  EXPECT_AS_STRING(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.pointer,
      "/$defs/0/properties/foo");
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.required);
  EXPECT_FALSE(
      std::get<CodegenIRObject>(result.at(5)).members.at(0).second.immutable);
  EXPECT_TRUE(std::holds_alternative<bool>(
      std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_TRUE(
      std::get<bool>(std::get<CodegenIRObject>(result.at(5)).additional));
  EXPECT_EQ(std::get<CodegenIRObject>(result.at(5)).pattern.size(), 0);

  EXPECT_IR_REFERENCE(result, 6, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(6)).symbol);
}

TEST(unsatisfiable_type_and_enum) {
  const sourcemeta::core::JSON schema{sourcemeta::core::parse_json(R"JSON({
    "$schema": "https://json-schema.org/draft/2020-12/schema",
    "type": "string",
    "enum": [ 1 ]
  })JSON")};

  const auto result{sourcemeta::blaze::compile(
      schema, sourcemeta::core::schema_walker,
      sourcemeta::core::schema_resolver, sourcemeta::blaze::default_compiler)};

  using namespace sourcemeta::blaze;

  EXPECT_EQ(result.size(), 3);

  EXPECT_IR_REFERENCE(result, 0, "/allOf/0", "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(0)).symbol, "0");

  EXPECT_IR_IMPOSSIBLE(result, 1, "/$defs/0");
  EXPECT_SYMBOL(std::get<CodegenIRImpossible>(result.at(1)).symbol, "0");

  EXPECT_IR_REFERENCE(result, 2, "", "/allOf/0");
  EXPECT_SYMBOL(std::get<CodegenIRReference>(result.at(2)).symbol);
}
