export type Payment_0 = _Payment_0;

export type Payment_9Phone = Payment_10;

export type Payment_9Credit_card = Payment_10;

export type Payment_9Country_code = Payment_10;

export type Payment_9Billing_zip = Payment_10;

export type Payment_9Billing_address = Payment_10;

export type Payment_9AdditionalProperties = Payment_3;

export interface Payment_9 {
  "credit_card"?: Payment_9Credit_card;
  "billing_address"?: Payment_9Billing_address;
  "billing_zip"?: Payment_9Billing_zip;
  "phone"?: Payment_9Phone;
  "country_code"?: Payment_9Country_code;
  [key: string]: unknown | undefined;
}

export type Payment_8Phone = Payment_3;

export type Payment_8Country_code = Payment_3;

export type Payment_8AdditionalProperties = Payment_3;

export interface Payment_8 {
  "phone": Payment_8Phone;
  "country_code": Payment_8Country_code;
  [key: string]: unknown | undefined;
}

export type Payment_7Phone = Payment_4;

export type Payment_7AdditionalProperties = Payment_3;

export interface Payment_7 {
  "phone"?: Payment_7Phone;
  [key: string]: unknown | undefined;
}

export type Payment_6_1 = Payment_8;

export type Payment_6_0 = Payment_7;

export type Payment_6 =
  Payment_6_0 |
  Payment_6_1;

export type Payment_5Credit_card = Payment_3;

export type Payment_5Billing_zip = Payment_3;

export type Payment_5Billing_address = Payment_3;

export type Payment_5AdditionalProperties = Payment_3;

export interface Payment_5 {
  "credit_card": Payment_5Credit_card;
  "billing_address": Payment_5Billing_address;
  "billing_zip": Payment_5Billing_zip;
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

export type Payment_10 = string;

export type Payment_1_1 = Payment_5;

export type Payment_1_0 = Payment_2;

export type Payment_1 =
  Payment_1_0 |
  Payment_1_1;

export type Payment_0_2 = Payment_9;

export type Payment_0_1 = Payment_6;

export type Payment_0_0 = Payment_1;

export type _Payment_0 =
  Payment_0_0 &
  Payment_0_1 &
  Payment_0_2;

export type Payment = Payment_0;
