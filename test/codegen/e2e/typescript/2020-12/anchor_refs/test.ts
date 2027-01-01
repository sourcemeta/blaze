import {
  _ColorScheme_0,
  ColorScheme_3
} from "./expected";

// Valid: minimal required fields
const minimal: _ColorScheme_0 = {
  primary: { r: 255, g: 0, b: 0 },
  secondary: { r: 0, g: 255, b: 0 }
};

// Valid: all fields including optional
const complete: _ColorScheme_0 = {
  primary: { r: 255, g: 0, b: 0, alpha: 1.0 },
  secondary: { r: 0, g: 255, b: 0, alpha: 0.8 },
  background: { r: 255, g: 255, b: 255, alpha: 1.0 }
};

// Valid: color with optional alpha
const colorWithAlpha: ColorScheme_3 = {
  r: 128,
  g: 128,
  b: 128,
  alpha: 0.5
};

// Valid: color without alpha
const colorWithoutAlpha: ColorScheme_3 = {
  r: 0,
  g: 0,
  b: 0
};

// Invalid: missing required r
// @ts-expect-error
const missingR: ColorScheme_3 = {
  g: 255,
  b: 255
};

// Invalid: missing required g
// @ts-expect-error
const missingG: ColorScheme_3 = {
  r: 255,
  b: 255
};

// Invalid: missing required b
// @ts-expect-error
const missingB: ColorScheme_3 = {
  r: 255,
  g: 255
};

// Invalid: r must be number
const invalidR: ColorScheme_3 = {
  // @ts-expect-error
  r: "255",
  g: 0,
  b: 0
};

// Invalid: alpha must be number
const invalidAlpha: ColorScheme_3 = {
  r: 255,
  g: 0,
  b: 0,
  // @ts-expect-error
  alpha: "1.0"
};

// Invalid: extra property on color (additionalProperties: false)
const invalidColorExtra: ColorScheme_3 = {
  r: 255,
  g: 0,
  b: 0,
  // @ts-expect-error
  name: "red"
};

// Invalid: missing required primary
// @ts-expect-error
const missingPrimary: _ColorScheme_0 = {
  secondary: { r: 0, g: 255, b: 0 }
};

// Invalid: missing required secondary
// @ts-expect-error
const missingSecondary: _ColorScheme_0 = {
  primary: { r: 255, g: 0, b: 0 }
};

// Invalid: extra property on root (additionalProperties: false)
const invalidRootExtra: _ColorScheme_0 = {
  primary: { r: 255, g: 0, b: 0 },
  secondary: { r: 0, g: 255, b: 0 },
  // @ts-expect-error
  accent: { r: 255, g: 255, b: 0 }
};

// Invalid: primary with wrong type
const invalidPrimaryType: _ColorScheme_0 = {
  // @ts-expect-error
  primary: "red",
  secondary: { r: 0, g: 255, b: 0 }
};
