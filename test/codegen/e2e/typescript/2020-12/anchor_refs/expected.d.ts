export type ColorScheme_0 = _ColorScheme_0;

export type ColorScheme_5 = number;

export type ColorScheme_4 = number;

export type ColorScheme_3R = ColorScheme_5;

export type ColorScheme_3G = ColorScheme_5;

export type ColorScheme_3B = ColorScheme_5;

export type ColorScheme_3Alpha = ColorScheme_4;

export type ColorScheme_3AdditionalProperties = ColorScheme_1;

export interface ColorScheme_3 {
  "r": ColorScheme_3R;
  "g": ColorScheme_3G;
  "b": ColorScheme_3B;
  "alpha"?: ColorScheme_3Alpha;
}

export type ColorScheme_1 = never;

export type ColorScheme_0Secondary = ColorScheme_3;

export type ColorScheme_0Primary = ColorScheme_3;

export type ColorScheme_0Background = ColorScheme_3;

export type ColorScheme_0AdditionalProperties = ColorScheme_1;

export interface _ColorScheme_0 {
  "primary": ColorScheme_0Primary;
  "secondary": ColorScheme_0Secondary;
  "background"?: ColorScheme_0Background;
}

export type ColorScheme = ColorScheme_0;
