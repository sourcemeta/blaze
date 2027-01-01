export type Shape_0 = _Shape_0;

export type Shape_7 = number;

export type Shape_6Radius = Shape_7;

export type Shape_6AdditionalProperties = Shape_2;

export interface Shape_6 {
  "radius": Shape_6Radius;
  [key: string]: unknown | undefined;
}

export type Shape_5 = "circle";

export type Shape_4Kind = Shape_5;

export type Shape_4AdditionalProperties = Shape_2;

export interface Shape_4 {
  "kind": Shape_4Kind;
  [key: string]: unknown | undefined;
}

export type Shape_3 = number;

export type Shape_2 = unknown;

export type Shape_1Sides = Shape_3;

export type Shape_1AdditionalProperties = Shape_2;

export interface Shape_1 {
  "sides": Shape_1Sides;
  [key: string]: unknown | undefined;
}

export type Shape_0Then = Shape_6;

export type Shape_0If = Shape_4;

export type Shape_0Else = Shape_1;

// (if & then) | else approximation: the else branch is wider than what
// JSON Schema allows, as TypeScript cannot express type negation
export type _Shape_0 =
  (Shape_0If & Shape_0Then) | Shape_0Else;

export type Shape = Shape_0;
