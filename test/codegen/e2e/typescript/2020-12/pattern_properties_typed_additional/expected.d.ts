export type Mixed_0 = _Mixed_0;

export type Mixed_3 = string;

export type Mixed_2 = number;

export type Mixed_1 = boolean;

export type Mixed_0Name = Mixed_3;

export type Mixed_0X = Mixed_2;

export type Mixed_0AdditionalProperties = Mixed_1;

export interface _Mixed_0 {
  "name"?: Mixed_0Name;
  [key: `x-${string}`]: Mixed_0X;
  [key: string]:
    // As a notable limitation, TypeScript requires index signatures
    // to also include the types of all of its properties, so we must
    // match a superset of what JSON Schema allows
    Mixed_0Name |
    Mixed_0X |
    Mixed_0AdditionalProperties |
    undefined;
}

export type Mixed = Mixed_0;
