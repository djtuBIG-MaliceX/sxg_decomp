// sub_3A883 @ 0x3a883 size 0x93
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3A883(_BYTE *a1, _BYTE *a2, unsigned __int8 *a3, unsigned __int8 *a4)
{
  int v4; // ecx
  char v5; // al
  unsigned __int8 v6; // dl
  unsigned __int8 v7; // cl
  bool v8; // zf

  v4 = (int)a1;
  a2[125] = a1[221];
  v5 = a1[7];
  a2[5] = 0;
  a2[132] = v5;
  a2[127] = a4[3];
  a2[126] = *a4;
  a2[133] = a4[24];
  v6 = a4[26];
  a2[141] = v6;
  if ( a4[26] != 0 )
  {
    LOBYTE(v4) = 0;
  }
  else
  {
    v7 = a1[252];
    v6 = *a4;
    if ( v7 <= 9u )
    {
      v8 = v7 == 7;
      v4 = v6;
      if ( v8 )
        LOBYTE(v4) = byte_50448[v6];
      else
        LOBYTE(v4) = byte_503C8[v6];
    }
    else
    {
      v4 = v6;
      LOBYTE(v4) = byte_50348[v6];
    }
  }
  a2[144] = v4;
  sub_37A42(v4, v6, (int)a2, a3, a4);
  return sub_39560((int)a2);
}

