import { Root } from "./expected";

// Valid: the reference lands on the schema the evaluation starts at, which is
// the one carrying the outermost anchor of that name
const nested: Root = { child: {} };

// Valid: that schema carries the anchor too, so the reference repeats
const deeper: Root = { child: { child: {} } };

// Valid: what `contains` asks of the array says nothing about what it holds
const list: Root = { list: [ 1, "text", null ] };

// Invalid: the anchor reached only by `contains` is never the one answered
// @ts-expect-error - child must be an object
const leaf: Root = { child: "text" };

// Invalid: a number is neither anchor
// @ts-expect-error - child must be an object
const number: Root = { child: 1 };

// Invalid: the document says an instance is an object
// @ts-expect-error - must be an object
const text: Root = "text";
