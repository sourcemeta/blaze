export type Schema_0 = _Schema_0;

export type Schema_3 = string;

export type Schema_1 = never;

export type Schema_0SayHello = Schema_3;

export type Schema_0PathToFile = Schema_3;

export type Schema_0MyPropertyName = Schema_3;

export type Schema_0Line1Line2 = Schema_3;

export type Schema_0Col1Col2 = Schema_3;

export type Schema_0Class = Schema_3;

export type Schema_0_123abc = Schema_3;

export type Schema_0$specialChars = Schema_3;

export type Schema_0AdditionalProperties = Schema_1;

export interface _Schema_0 {
  "say \"hello\""?: Schema_0SayHello;
  "path\\to\\file"?: Schema_0PathToFile;
  "line1\nline2"?: Schema_0Line1Line2;
  "col1\tcol2"?: Schema_0Col1Col2;
  "$special@chars"?: Schema_0$specialChars;
  "my property name"?: Schema_0MyPropertyName;
  "123abc"?: Schema_0_123abc;
  "class"?: Schema_0Class;
}

export type Schema = Schema_0;
