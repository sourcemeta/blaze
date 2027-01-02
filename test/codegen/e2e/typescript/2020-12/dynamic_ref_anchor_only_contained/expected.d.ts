export type Root_0 = _Root_0;

export type Root_2Items = Root_1;

export type Root_2 = Root_2Items[];

export type Root_1 = unknown;

export type Root_0List = Root_2;

export type Root_0Child = _Root_0;

export type Root_0AdditionalProperties = Root_1;

export interface _Root_0 {
  "child"?: Root_0Child;
  "list"?: Root_0List;
  [key: string]: unknown | undefined;
}

export type Root = Root_0;
