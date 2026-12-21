// sub_31902 @ 0x31902 size 0x60
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_31902(__int16 a1, unsigned __int16 a2, unsigned __int8 a3)
{
  unsigned __int16 v3; // cx
  char *v4; // eax

  v3 = a1 + 2 * ((a2 >> 5 << 11) + a2 % 32);
  if ( v3 < 0x440u || v3 >= 0x600u )
    goto LABEL_7;
  v4 = &byte_EB080[v3];
  if ( *v4 != a3 )
  {
    *v4 = a3;
LABEL_7:
    LOWORD(v4) = sub_31870(v3, a3);
    return (__int16)v4;
  }
  if ( v3 >= 0x4C0u && v3 < 0x540u )
    goto LABEL_7;
  return (__int16)v4;
}

