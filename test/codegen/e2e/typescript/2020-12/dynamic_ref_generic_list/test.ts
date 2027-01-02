import { StringList } from "./expected";

// Valid: the reference lands on the string item the starting schema defines,
// rather than on the unconstrained item the generic list carries
const strings: StringList = [ "hello", "world" ];

// Valid: an empty list asks nothing of its items
const empty: StringList = [];

// Invalid: numbers are not strings
// @ts-expect-error - items must be strings
const numbers: StringList = [ 1, 2, 3 ];

// Invalid: one item of another type is enough
// @ts-expect-error - items must be strings
const mixed: StringList = [ "hello", 42, true, null ];

// Invalid: objects are not strings
// @ts-expect-error - items must be strings
const objects: StringList = [ { key: "value" } ];

// Invalid: the document says an instance is an array
// @ts-expect-error - must be an array
const notArray: StringList = "hello";

// Invalid: undefined is not a JSON value
// @ts-expect-error - items must be strings
const undefinedItem: StringList = [ undefined ];
