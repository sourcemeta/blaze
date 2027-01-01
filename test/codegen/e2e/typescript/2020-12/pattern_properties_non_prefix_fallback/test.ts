import { _Fallback_0 } from "./expected";

const test1: _Fallback_0 = {
  name: "hello",
  "user_id": 42
};

// Name wrong type
const test2: _Fallback_0 = {
  // @ts-expect-error
  name: 123
};

// Any extra key is allowed (additionalProperties defaults to true)
const test3: _Fallback_0 = {
  name: "hello",
  extra: true
};
