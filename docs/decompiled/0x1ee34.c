// sub_1EE34 @ 0x1ee34 size 0x14
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1EE34(int a1)
{
  return ((125 * (a1 - 64)) >> 4) & 0x3FF;
}

