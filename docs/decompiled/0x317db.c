// sub_317DB @ 0x317db size 0x4b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_317DB(int a1, unsigned __int16 a2, int a3)
{
  int v3; // eax

  v3 = a1 + 2 * ((a2 >> 5 << 11) + a2 % 32);
  if ( (unsigned __int16)v3 >= 0x400u && (unsigned __int16)v3 < 0x440u )
    dword_EA680[(unsigned __int16)v3] = a3;
  return sub_15EE8(12, (_BYTE *)(unsigned __int16)v3, a3);
}

