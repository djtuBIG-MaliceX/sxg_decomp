// sub_3178E @ 0x3178e size 0x4d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3178E(int a1, unsigned __int16 a2, unsigned __int8 a3)
{
  int v3; // eax

  v3 = a1 + 2 * ((a2 >> 5 << 11) + a2 % 32);
  if ( (unsigned __int16)v3 >= 0x440u && (unsigned __int16)v3 < 0x600u )
    byte_EB080[(unsigned __int16)v3] = a3;
  return sub_15EE8(12, (_BYTE *)(unsigned __int16)v3, a3);
}

