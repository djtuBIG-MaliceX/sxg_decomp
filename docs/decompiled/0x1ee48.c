// sub_1EE48 @ 0x1ee48 size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1EE48(int a1)
{
  return ((94 * (a1 - 64)) >> 4) & 0x3FF;
}

