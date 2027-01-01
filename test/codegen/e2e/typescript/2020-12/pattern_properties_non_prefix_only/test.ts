import { _NonPrefix_0 } from "./expected";

// Any key, any value (falls back to [key: string]: unknown)
const test1: _NonPrefix_0 = {
  "user_id": 42
};

const test2: _NonPrefix_0 = {
  "user_id": 42,
  other: "hello"
};

const test3: _NonPrefix_0 = {};
