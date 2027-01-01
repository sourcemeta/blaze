export type Test_0 = _Test_0;

export type Test_3 = string;

export type Test_1 = never;

export type Test_0WithUs = Test_3;

export type Test_0WithFormfeed = Test_3;

export type Test_0WithBackspace = Test_3;

export type Test_0WithSoh = Test_3;

export type Test_0WithNull = Test_3;

export type Test_0Normal = Test_3;

export type Test_0AdditionalProperties = Test_1;

export interface _Test_0 {
  "normal"?: Test_0Normal;
  "with\bbackspace"?: Test_0WithBackspace;
  "with\fformfeed"?: Test_0WithFormfeed;
  "with\u0000null"?: Test_0WithNull;
  "with\u0001soh"?: Test_0WithSoh;
  "with\u001fus"?: Test_0WithUs;
}

export type Test = Test_0;
