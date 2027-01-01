import { _VocabTest_0 } from "./expected";

// additionalProperties: false

// Valid: minimal required fields
const minimal: _VocabTest_0 = {
  name: "test",
  value: 42
};

// Valid: all fields
const complete: _VocabTest_0 = {
  name: "test",
  value: 42,
  optional: true
};

// Valid: optional as false
const optionalFalse: _VocabTest_0 = {
  name: "test",
  value: 42,
  optional: false
};

// Invalid: missing required name
// @ts-expect-error
const missingName: _VocabTest_0 = {
  value: 42
};

// Invalid: missing required value
// @ts-expect-error
const missingValue: _VocabTest_0 = {
  name: "test"
};

// Invalid: name must be string
const invalidName: _VocabTest_0 = {
  // @ts-expect-error
  name: 123,
  value: 42
};

// Invalid: value must be number
const invalidValue: _VocabTest_0 = {
  name: "test",
  // @ts-expect-error
  value: "42"
};

// Invalid: optional must be boolean
const invalidOptional: _VocabTest_0 = {
  name: "test",
  value: 42,
  // @ts-expect-error
  optional: "yes"
};

// Invalid: extra property (additionalProperties: false)
const invalidExtra: _VocabTest_0 = {
  name: "test",
  value: 42,
  // @ts-expect-error
  extra: "not allowed"
};
