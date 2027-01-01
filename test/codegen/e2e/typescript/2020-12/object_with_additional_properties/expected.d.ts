export type Person_0 = _Person_0;

export type Person_2 = number;

export type Person_1 = string;

export type Person_0Name = Person_1;

export type Person_0Age = Person_2;

export type Person_0AdditionalProperties = Person_1;

export interface _Person_0 {
  "name": Person_0Name;
  "age"?: Person_0Age;
  [key: string]:
    // As a notable limitation, TypeScript requires index signatures
    // to also include the types of all of its properties, so we must
    // match a superset of what JSON Schema allows
    Person_0Name |
    Person_0Age |
    Person_0AdditionalProperties |
    undefined;
}

export type Person = Person_0;
