export type Person_0 = _Person_0;

export type Person_6 = number;

export type Person_5Age = Person_6;

export type Person_5AdditionalProperties = Person_2;

export interface Person_5 {
  "age": Person_5Age;
}

export type Person_4 = string;

export type Person_2 = never;

export type Person_1Name = Person_4;

export type Person_1AdditionalProperties = Person_2;

export interface Person_1 {
  "name": Person_1Name;
}

export type Person_0_1 = Person_5;

export type Person_0_0 = Person_1;

export type _Person_0 =
  Person_0_0 &
  Person_0_1;

export type Person = Person_0;
