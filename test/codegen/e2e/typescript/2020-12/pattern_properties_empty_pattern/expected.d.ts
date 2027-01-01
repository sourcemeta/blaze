export type EmptyPattern_0 = _EmptyPattern_0;

export type EmptyPattern_4 = string;

export type EmptyPattern_3 = number;

export type EmptyPattern_1 = never;

export type EmptyPattern_0Name = EmptyPattern_4;

export type __EmptyPattern_0 = EmptyPattern_3;

export type EmptyPattern_0AdditionalProperties = EmptyPattern_1;

export interface _EmptyPattern_0 {
  "name"?: EmptyPattern_0Name;
  [key: string]:
    // As a notable limitation, TypeScript requires index signatures
    // to also include the types of all of its properties, so we must
    // match a superset of what JSON Schema allows
    EmptyPattern_0Name |
    __EmptyPattern_0 |
    undefined;
}

export type EmptyPattern = EmptyPattern_0;
