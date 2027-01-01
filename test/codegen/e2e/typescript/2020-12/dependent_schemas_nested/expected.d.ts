export type Record_0 = _Record_0;

export type Record_9 = number;

export type Record_8Code = Record_9;

export type Record_8AdditionalProperties = Record_3;

export interface Record_8 {
  "code": Record_8Code;
  [key: string]: unknown | undefined;
}

export type Record_7Details = Record_8;

export type Record_7AdditionalProperties = Record_3;

export interface Record_7 {
  "details": Record_7Details;
  [key: string]: unknown | undefined;
}

export type Record_6Category = Record_3;

export type Record_6AdditionalProperties = Record_3;

export interface Record_6 {
  "category": Record_6Category;
  [key: string]: unknown | undefined;
}

export type Record_5_1 = Record_7;

export type Record_5_0 = Record_6;

export type Record_5 =
  Record_5_0 &
  Record_5_1;

export type Record_4 = never;

export type Record_3 = unknown;

export type Record_2Category = Record_4;

export type Record_2AdditionalProperties = Record_3;

export interface Record_2 {
  "category"?: Record_2Category;
  [key: string]: unknown | undefined;
}

export type Record_11 = string;

export type Record_10Category = Record_11;

export type Record_10AdditionalProperties = Record_3;

export interface Record_10 {
  "category"?: Record_10Category;
  [key: string]: unknown | undefined;
}

export type Record_1_1 = Record_5;

export type Record_1_0 = Record_2;

export type Record_1 =
  Record_1_0 |
  Record_1_1;

export type Record_0_1 = Record_10;

export type Record_0_0 = Record_1;

export type _Record_0 =
  Record_0_0 &
  Record_0_1;

export type Record = Record_0;
