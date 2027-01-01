export type Payment_0 = _Payment_0;

export type Payment_9Credit_card = Payment_8;

export type Payment_9AdditionalProperties = Payment_3;

export interface Payment_9 {
  "credit_card"?: Payment_9Credit_card;
  [key: string]: unknown | undefined;
}

export type Payment_8 = string;

export type Payment_7Billing_address = Payment_8;

export type Payment_7AdditionalProperties = Payment_3;

export interface Payment_7 {
  "billing_address": Payment_7Billing_address;
  [key: string]: unknown | undefined;
}

export type Payment_6Credit_card = Payment_3;

export type Payment_6AdditionalProperties = Payment_3;

export interface Payment_6 {
  "credit_card": Payment_6Credit_card;
  [key: string]: unknown | undefined;
}

export type Payment_5_1 = Payment_7;

export type Payment_5_0 = Payment_6;

export type Payment_5 =
  Payment_5_0 &
  Payment_5_1;

export type Payment_4 = never;

export type Payment_3 = unknown;

export type Payment_2Credit_card = Payment_4;

export type Payment_2AdditionalProperties = Payment_3;

export interface Payment_2 {
  "credit_card"?: Payment_2Credit_card;
  [key: string]: unknown | undefined;
}

export type Payment_1_1 = Payment_5;

export type Payment_1_0 = Payment_2;

export type Payment_1 =
  Payment_1_0 |
  Payment_1_1;

export type Payment_0_1 = Payment_9;

export type Payment_0_0 = Payment_1;

export type _Payment_0 =
  Payment_0_0 &
  Payment_0_1;

export type Payment = Payment_0;
