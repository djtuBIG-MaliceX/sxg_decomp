// sub_34BF2 @ 0x34bf2 size 0x11b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_34BF2(_BYTE *a1)
{
  char v2; // al
  char v3; // bl
  char v4; // cl
  char v5; // dl
  char v6; // cl
  char v7; // cl
  char *v8; // eax
  char v9; // cl
  char v10; // al
  char v13; // [esp+Bh] [ebp-1h]
  char v14; // [esp+17h] [ebp+Bh]

  v2 = a1[7];
  v3 = 0;
  if ( v2 != 0 )
  {
    if ( v2 == 1 )
    {
      v6 = a1[260];
      v13 = v6;
      if ( v6 == 127 )
      {
        v3 = a1[261];
        v7 = a1[262];
      }
      else if ( v6 == 120 )
      {
        v3 = a1[265];
        v7 = a1[266];
      }
      else
      {
        v3 = a1[263];
        v7 = a1[264];
      }
      v14 = v7;
      a1[253] = 1;
    }
    else
    {
      v8 = (char *)&unk_CF200 + 7 * (unsigned __int8)(v2 - 2);
      v9 = *v8;
      v13 = *v8;
      if ( byte_CF1E0 != 1 || v9 == 127 )
      {
        v3 = v8[1];
        v10 = v8[2];
      }
      else if ( v9 == 120 )
      {
        v3 = v8[5];
        v10 = v8[6];
      }
      else
      {
        v3 = v8[3];
        v10 = v8[4];
      }
      v14 = v10;
      sub_39639(a1);
      v2 = a1[7];
      a1[253] = v2;
    }
    goto LABEL_22;
  }
  if ( byte_CF1E0 != 1 )
  {
    v13 = 0;
    v14 = 0;
LABEL_22:
    v4 = v13;
    goto LABEL_23;
  }
  v4 = a1[255];
  if ( v4 == 121 )
  {
    v3 = a1[258];
    v5 = a1[259];
  }
  else
  {
    v3 = a1[256];
    v5 = a1[257];
  }
  v14 = v5;
LABEL_23:
  a1[104] = v4;
  a1[1] = v4;
  a1[105] = v3;
  a1[2] = v3;
  a1[106] = v14;
  a1[3] = v14;
  a1[254] = v2;
  sub_33546((int)a1);
  return sub_34818((int)a1);
}

