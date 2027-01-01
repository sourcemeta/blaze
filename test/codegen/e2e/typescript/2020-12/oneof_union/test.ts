import { _OneOfTest_0 } from "./expected";

// Valid: value as string
const withString: _OneOfTest_0 = {
  value: "hello"
};

// Valid: value as integer
const withInteger: _OneOfTest_0 = {
  value: 42
};

// Valid: value as boolean
const withBoolean: _OneOfTest_0 = {
  value: true
};

// Valid: with status from first enum
const withPendingStatus: _OneOfTest_0 = {
  value: "test",
  status: "pending"
};

// Valid: with status from second enum
const withCompletedStatus: _OneOfTest_0 = {
  value: 123,
  status: "completed"
};

// Invalid: value cannot be null
const invalidNull: _OneOfTest_0 = {
  // @ts-expect-error
  value: null
};

// Invalid: value cannot be object
const invalidObject: _OneOfTest_0 = {
  // @ts-expect-error
  value: { foo: "bar" }
};

// Invalid: status must be one of the allowed values
const invalidStatus: _OneOfTest_0 = {
  value: "test",
  // @ts-expect-error
  status: "unknown"
};

// Invalid: missing required value
// @ts-expect-error
const missingValue: _OneOfTest_0 = {
  status: "active"
};
