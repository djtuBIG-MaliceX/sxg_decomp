// sub_31991 @ 0x31991 size 0x4e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_31991(int a1, unsigned __int16 a2, int a3)
{
  int v3; // ecx
  int *v4; // eax

  v3 = a1 + 2 * ((a2 >> 5 << 11) + a2 % 32);
  if ( (unsigned __int16)v3 < 0x400u || (unsigned __int16)v3 >= 0x440u )
    goto LABEL_5;
  v4 = &dword_EA680[(unsigned __int16)v3];
  if ( *v4 != a3 )
  {
    *v4 = a3;
LABEL_5:
    LOWORD(v4) = sub_31870(v3, a3);
  }
  return (__int16)v4;
}

