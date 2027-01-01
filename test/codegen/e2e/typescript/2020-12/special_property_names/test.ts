import { _Schema_0 } from "./expected";


// Valid: object with special property names
const valid: _Schema_0 = {
  "say \"hello\"": "greeting",
  "path\\to\\file": "/usr/local/bin",
  "line1\nline2": "multiline",
  "col1\tcol2": "tabbed",
  "$special@chars": "special",
  "my property name": "spaced",
  "123abc": "starts with number",
  "class": "reserved word"
};

// Valid: partial object
const partial: _Schema_0 = {
  "class": "only class property"
};

// Valid: empty object (all properties optional)
const empty: _Schema_0 = {};

// Invalid: extra property (additionalProperties: false)
const extraProperty: _Schema_0 = {
  "class": "valid",
  // @ts-expect-error - extra property not allowed
  extra: "not allowed"
};

// Invalid: wrong type for property
const wrongType: _Schema_0 = {
  // @ts-expect-error - class must be string
  "class": 123
};
