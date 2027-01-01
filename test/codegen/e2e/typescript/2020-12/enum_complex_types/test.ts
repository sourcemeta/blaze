import {
  _ComplexEnum_0,
  ComplexEnum_6,
  ComplexEnum_3,
  ComplexEnum_4,
  ComplexEnum_5
} from "./expected";


// Valid: empty object (all optional)
const empty: _ComplexEnum_0 = {};

// Valid: status with each enum value
const status200: _ComplexEnum_0 = {
  status: { code: 200, message: "OK" }
};

const status404: _ComplexEnum_0 = {
  status: { code: 404, message: "Not Found" }
};

const status500: _ComplexEnum_0 = {
  status: { code: 500, message: "Internal Server Error" }
};

// Valid: coordinates with each enum value
const coordsOrigin: _ComplexEnum_0 = {
  coordinates: [ 0, 0 ]
};

const coordsPositive: _ComplexEnum_0 = {
  coordinates: [ 1, 1 ]
};

const coordsNegative: _ComplexEnum_0 = {
  coordinates: [ -1, -1 ]
};

// Valid: fixedConfig with exact const value
const withFixedConfig: _ComplexEnum_0 = {
  fixedConfig: { enabled: true, maxRetries: 3 }
};

// Valid: fixedList with exact const value
const withFixedList: _ComplexEnum_0 = {
  fixedList: [ "read", "write", "execute" ]
};

// Valid: all fields
const complete: _ComplexEnum_0 = {
  status: { code: 200, message: "OK" },
  coordinates: [ 0, 0 ],
  fixedConfig: { enabled: true, maxRetries: 3 },
  fixedList: [ "read", "write", "execute" ]
};

// Invalid: status with wrong code
const invalidStatusCode: _ComplexEnum_0 = {
  // @ts-expect-error - status must be one of the enum objects
  status: { code: 201, message: "Created" }
};

// Invalid: status with mismatched code/message
const invalidStatusMismatch: _ComplexEnum_0 = {
  // @ts-expect-error - code 200 must have message "OK"
  status: { code: 200, message: "Not Found" }
};

// Invalid: coordinates not in enum
const invalidCoords: _ComplexEnum_0 = {
  // @ts-expect-error - coordinates must be [0,0], [1,1], or [-1,-1]
  coordinates: [ 2, 2 ]
};

// Invalid: coordinates with mixed values
const invalidCoordsMixed: _ComplexEnum_0 = {
  // @ts-expect-error - coordinates must be exactly one of the enum values
  coordinates: [ 0, 1 ]
};

// Invalid: fixedConfig with wrong enabled value
const invalidFixedConfigEnabled: _ComplexEnum_0 = {
  // @ts-expect-error - fixedConfig must be exactly {enabled: true, maxRetries: 3}
  fixedConfig: { enabled: false, maxRetries: 3 }
};

// Invalid: fixedConfig with wrong maxRetries value
const invalidFixedConfigRetries: _ComplexEnum_0 = {
  // @ts-expect-error - fixedConfig must be exactly {enabled: true, maxRetries: 3}
  fixedConfig: { enabled: true, maxRetries: 5 }
};

// Invalid: fixedList with wrong values
const invalidFixedListValues: _ComplexEnum_0 = {
  // @ts-expect-error - fixedList must be exactly ["read", "write", "execute"]
  fixedList: [ "read", "write", "delete" ]
};

// Invalid: fixedList with wrong order
const invalidFixedListOrder: _ComplexEnum_0 = {
  // @ts-expect-error - fixedList must be exactly ["read", "write", "execute"]
  fixedList: [ "write", "read", "execute" ]
};

// Invalid: fixedList with different length
const invalidFixedListLength: _ComplexEnum_0 = {
  // @ts-expect-error - fixedList must be exactly 3 elements
  fixedList: [ "read", "write" ]
};

// Invalid: extra property (additionalProperties: false)
const extraProperty: _ComplexEnum_0 = {
  status: { code: 200, message: "OK" },
  // @ts-expect-error - extra property not allowed
  extra: "not allowed"
};

// Test standalone types
const validStatus1: ComplexEnum_6 = { code: 200, message: "OK" };
const validStatus2: ComplexEnum_6 = { code: 404, message: "Not Found" };
const validStatus3: ComplexEnum_6 = { code: 500, message: "Internal Server Error" };
// @ts-expect-error - must be one of the enum values
const invalidStatusStandalone: ComplexEnum_6 = { code: 201, message: "Created" };

const validCoords1: ComplexEnum_3 = [ 0, 0 ];
const validCoords2: ComplexEnum_3 = [ 1, 1 ];
const validCoords3: ComplexEnum_3 = [ -1, -1 ];
// @ts-expect-error - must be one of the enum values
const invalidCoordsStandalone: ComplexEnum_3 = [ 0, 1 ];

const validConfig: ComplexEnum_4 = { enabled: true, maxRetries: 3 };
// @ts-expect-error - must match const exactly
const invalidConfig: ComplexEnum_4 = { enabled: true, maxRetries: 10 };

const validList: ComplexEnum_5 = [ "read", "write", "execute" ];
// @ts-expect-error - must match const exactly
const invalidList: ComplexEnum_5 = [ "read", "write" ];
