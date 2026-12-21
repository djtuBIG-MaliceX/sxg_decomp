// sub_319DF @ 0x319df size 0x32
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_319DF(__int16 a1, unsigned __int16 a2)
{
  return sub_15EE8(13, (_BYTE *)(unsigned __int16)(a1 + 2 * ((a2 >> 5 << 11) + a2 % 32)), 0);
}

