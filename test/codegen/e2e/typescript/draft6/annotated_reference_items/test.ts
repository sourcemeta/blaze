import { Document } from "./expected";

// Valid: an item is the string the entry the reference names says it is
const items: Document = [ "text" ];

// Valid: an array of anything the items say includes an empty one
const empty: Document = [];

// Invalid: a number is not what the entry the reference names says an item is
// @ts-expect-error
const numbers: Document = [ 1 ];
