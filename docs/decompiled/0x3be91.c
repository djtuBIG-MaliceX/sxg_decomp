// sub_3BE91 @ 0x3be91 size 0x95
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3BE91(int a1, unsigned __int8 *a2)
{
  signed __int8 v2; // cl
  __int16 v3; // ax
  __int16 v4; // dx
  __int16 v5; // dx
  unsigned __int8 v6; // cl
  __int16 v7; // ax
  __int16 v8; // t2
  char v9; // dl
  __int16 v10; // t2

  v2 = *(_BYTE *)(a1 + 16);
  a2[6] = v2;
  v3 = *(unsigned __int8 *)(a1 + 15);
  if ( v3 != 5 )
  {
    if ( a2[10] != 0 )
    {
      if ( a2[14] != 0 )
        v4 = a2[12];
      else
        v4 = a2[11];
    }
    else
    {
      v4 = a2[1];
    }
    v5 = v4 - v2;
    if ( *(_BYTE *)(a1 + 15) != 0 )
    {
      v7 = v5 * (unsigned __int8)byte_50D18[*(unsigned __int8 *)(a1 + 15)];
      if ( v5 >= 0 )
      {
        v8 = v7 % 100;
        v3 = v7 / 100;
        v6 = v3 + v2;
        a2[7] = v8;
        goto LABEL_11;
      }
      v10 = (__int16)-v7 % 100;
      v3 = (__int16)-v7 / 100;
      v9 = v10;
      v6 = v2 - v3;
      if ( (_BYTE)v10 != 0 )
      {
        --v6;
        LOBYTE(v3) = 100 - v9;
        a2[7] = 100 - v9;
        goto LABEL_11;
      }
    }
    else
    {
      v6 = v5 + v2;
    }
    a2[7] = 0;
LABEL_11:
    a2[6] = v6;
    return v3;
  }
  a2[7] = 0;
  return v3;
}

