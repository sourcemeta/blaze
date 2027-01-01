export type Chain_0 = _Chain_0;

export type Chain_4 = string;

export type Chain_3Value = Chain_4;

export type Chain_3Next = Chain_3;

export type Chain_3AdditionalProperties = Chain_1;

export interface Chain_3 {
  "value": Chain_3Value;
  "next"?: Chain_3Next;
}

export type Chain_1 = never;

export type Chain_0Head = Chain_3;

export type Chain_0AdditionalProperties = Chain_1;

export interface _Chain_0 {
  "head": Chain_0Head;
}

export type Chain = Chain_0;
