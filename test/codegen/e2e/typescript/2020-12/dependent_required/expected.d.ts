export type Payment_0 = _Payment_0;

export type Payment_7 = string;

export type Payment_6Credit_card = Payment_7;

export type Payment_6Billing_address = Payment_7;

export type Payment_6AdditionalProperties = Payment_3;

export interface Payment_6 {
  "credit_card"?: Payment_6Credit_card;
  "billing_address"?: Payment_6Billing_address;
  [key: string]: unknown | undefined;
}

export type Payment_5Credit_card = Payment_3;

export type Payment_5Billing_address = Payment_3;

export type Payment_5AdditionalProperties = Payment_3;

export interface Payment_5 {
  "credit_card": Payment_5Credit_card;
  "billing_address": Payment_5Billing_address;
  [key: string]: unknown | undefined;
}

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

export type Payment_0_1 = Payment_6;

export type Payment_0_0 = Payment_1;

export type _Payment_0 =
  Payment_0_0 &
  Payment_0_1;

export type Payment = Payment_0;
