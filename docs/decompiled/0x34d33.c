// sub_34D33 @ 0x34d33 size 0x92
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_34D33(unsigned __int8 *a1)
{
  int v1; // eax
  int v2; // edi
  int v3; // eax
  unsigned __int8 v4; // al

  v1 = a1[105];
  BYTE1(v1) = a1[104];
  v2 = a1[106] | (v1 << 8);
  v3 = sub_31B1C(v2);
  if ( v3 != 0 )
  {
    if ( a1[104] != 0 )
      goto LABEL_10;
    LOWORD(v3) = a1[4] / 16;
    if ( a1[4] % 16 == 9 )
      goto LABEL_10;
  }
  v3 = sub_30EAA(v2);
  if ( v3 != 0 )
    goto LABEL_5;
  if ( byte_CF1E0 == 0 )
    return v3;
  LOBYTE(v3) = a1[104];
  if ( (unsigned __int8)v3 > 0x7Du || (_BYTE)v3 == 120 )
  {
LABEL_10:
    if ( a1[7] == 0 )
    {
      sub_33546((int)a1);
      v4 = a1[253];
      a1[254] = v4;
      a1[7] = v4;
      LOBYTE(v3) = sub_39639(a1);
    }
  }
  else
  {
LABEL_5:
    if ( a1[7] != 0 )
    {
      LOBYTE(v3) = sub_33546((int)a1);
      a1[7] = 0;
      a1[254] = 0;
    }
  }
  return v3;
}

