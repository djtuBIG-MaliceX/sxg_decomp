// sub_31962 @ 0x31962 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_31962(__int16 a1, unsigned __int16 a2, int a3)
{
  return sub_31870(a1 + 2 * ((a2 >> 5 << 11) + a2 % 32), a3);
}

