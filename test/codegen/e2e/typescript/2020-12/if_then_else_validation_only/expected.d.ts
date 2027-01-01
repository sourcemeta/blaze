export type PatternString_0 = _PatternString_0;

export type PatternString_5 = string;

export type PatternString_4 = string;

export type PatternString_3 = string;

export type PatternString_2 = string;

export type PatternString_1Then = PatternString_4;

export type PatternString_1If = PatternString_3;

export type PatternString_1Else = PatternString_2;

// (if & then) | else approximation: the else branch is wider than what
// JSON Schema allows, as TypeScript cannot express type negation
export type PatternString_1 =
  (PatternString_1If & PatternString_1Then) | PatternString_1Else;

export type PatternString_0_1 = PatternString_5;

export type PatternString_0_0 = PatternString_1;

export type _PatternString_0 =
  PatternString_0_0 &
  PatternString_0_1;

export type PatternString = PatternString_0;
