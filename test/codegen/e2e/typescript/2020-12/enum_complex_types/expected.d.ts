export type ComplexEnum_0 = _ComplexEnum_0;

export type ComplexEnum_6 = {
  "code": 200,
  "message": "OK"
} | {
  "code": 404,
  "message": "Not Found"
} | {
  "code": 500,
  "message": "Internal Server Error"
};

export type ComplexEnum_5 = [ "read", "write", "execute" ];

export type ComplexEnum_4 = {
  "enabled": true,
  "maxRetries": 3
};

export type ComplexEnum_3 = [ 0, 0 ] | [ 1, 1 ] | [ -1, -1 ];

export type ComplexEnum_1 = never;

export type ComplexEnum_0Status = ComplexEnum_6;

export type ComplexEnum_0FixedList = ComplexEnum_5;

export type ComplexEnum_0FixedConfig = ComplexEnum_4;

export type ComplexEnum_0Coordinates = ComplexEnum_3;

export type ComplexEnum_0AdditionalProperties = ComplexEnum_1;

export interface _ComplexEnum_0 {
  "status"?: ComplexEnum_0Status;
  "coordinates"?: ComplexEnum_0Coordinates;
  "fixedConfig"?: ComplexEnum_0FixedConfig;
  "fixedList"?: ComplexEnum_0FixedList;
}

export type ComplexEnum = ComplexEnum_0;
