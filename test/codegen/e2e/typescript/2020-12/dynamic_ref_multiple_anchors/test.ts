import { Root } from "./expected";

// Valid: the evaluation starts at the root, which carries the outermost anchor
// of that name, so the reference lands on its string item rather than on the
// number item the list defines
const strings: Root = [ "hello", "world" ];

// Valid: an empty list asks nothing of its items
const empty: Root = [];

// Invalid: the list's own item says number, and that one is never reached
// @ts-expect-error - items must be strings
const numbers: Root = [ 1, 2, 3 ];

// Invalid: one item of another type is enough
// @ts-expect-error - items must be strings
const mixed: Root = [ "hello", 42 ];

// Invalid: the document says an instance is an array
// @ts-expect-error - must be an array
const notArray: Root = "hello";

// Invalid: booleans are not strings
// @ts-expect-error - items must be strings
const invalidItem: Root = [ true ];

// Invalid: null is not a string
// @ts-expect-error - items must be strings
const nullItem: Root = [ null ];

// Invalid: objects are not strings
// @ts-expect-error - items must be strings
const objectItem: Root = [ { key: "value" } ];
