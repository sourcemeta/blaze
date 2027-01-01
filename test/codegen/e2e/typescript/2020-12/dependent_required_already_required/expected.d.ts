export type Payment_0 = _Payment_0;

export type Payment_2 = string;

export type Payment_1 = unknown;

export type Payment_0Credit_card = Payment_2;

export type Payment_0Billing_address = Payment_2;

export type Payment_0AdditionalProperties = Payment_1;

export interface _Payment_0 {
  "credit_card": Payment_0Credit_card;
  "billing_address": Payment_0Billing_address;
  [key: string]: unknown | undefined;
}

export type Payment = Payment_0;
