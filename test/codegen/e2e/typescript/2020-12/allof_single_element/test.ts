import { _Wrapper_0 } from "./expected";

// Valid: single-element allOf acts as the element itself
const valid: _Wrapper_0 = {
  value: "hello"
};

// Invalid: missing required value
// @ts-expect-error
const missingValue: _Wrapper_0 = {};
