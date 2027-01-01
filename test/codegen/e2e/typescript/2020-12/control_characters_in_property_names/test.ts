import { _Test_0 } from "./expected";

// Valid: object with control characters in property names
const validObject: _Test_0 = {
  "normal": "hello",
  "with\bbackspace": "value1",
  "with\fformfeed": "value2",
  "with\u0000null": "value3",
  "with\u0001soh": "value4",
  "with\u001fus": "value5"
};

// Valid: empty object (all properties are optional)
const emptyObject: _Test_0 = {};

// Valid: partial object
const partialObject: _Test_0 = {
  "normal": "just normal"
};

// Invalid: extra property not allowed
const extraProp: _Test_0 = {
  "normal": "hello",
  // @ts-expect-error - extra property not allowed
  "extra": "not allowed"
};

// Invalid: wrong type for property
const wrongType: _Test_0 = {
  // @ts-expect-error - must be string
  "normal": 123
};
