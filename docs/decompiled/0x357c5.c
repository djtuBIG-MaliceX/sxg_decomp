// sub_357C5 @ 0x357c5 size 0x36
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_357C5(unsigned __int16 a1)
{
  sub_3178E(1, 32 * (a1 >> 5), (a1 % 32) | 0x40);
  return (unsigned __int8)sub_319DF(1, 32 * (a1 >> 5));
}

