// sub_318BA @ 0x318ba size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_318BA(int a1, unsigned __int16 a2, unsigned __int8 a3)
{
  int v3; // eax

  v3 = a1 + 2 * ((a2 >> 5 << 11) + a2 % 32);
  if ( (unsigned __int16)v3 >= 0x440u && (unsigned __int16)v3 < 0x600u )
    byte_EB080[(unsigned __int16)v3] = a3;
  return sub_31870(v3, a3);
}

