// sub_348CC @ 0x348cc size 0xfc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_348CC(_BYTE *a1)
{
  char *v2; // eax
  char v3; // dl
  char v4; // bl
  char v5; // cl
  bool v6; // zf
  char *v7; // edi
  char v9; // [esp+10h] [ebp-4h]
  char v10; // [esp+1Ch] [ebp+8h]

  LOBYTE(v2) = a1[7];
  v3 = a1[1];
  v4 = a1[2];
  v5 = a1[3];
  v9 = v3;
  v10 = v5;
  if ( (_BYTE)v2 != 0 )
  {
    if ( (unsigned __int8)v2 == 1 )
    {
      a1[260] = v3;
      if ( v3 == 127 )
      {
        a1[261] = v4;
        a1[262] = v5;
      }
      else if ( v3 == 120 )
      {
        a1[265] = v4;
        a1[266] = v5;
      }
      else
      {
        a1[263] = v4;
        a1[264] = v5;
      }
    }
    else
    {
      v2 = (char *)&unk_CF200 + 7 * (unsigned __int8)((_BYTE)v2 - 2);
      v6 = byte_CF1E0 == 1;
      *v2 = v3;
      if ( v6 && v3 != 127 )
      {
        if ( v3 == 120 )
        {
          v2[5] = v4;
          v2[6] = v5;
        }
        else
        {
          v2[3] = v4;
          v2[4] = v5;
        }
      }
      else
      {
        v2[1] = v4;
        v2[2] = v5;
      }
    }
  }
  else
  {
    v7 = (char *)sub_3F468(v3, v4, v5);
    v2 = (char *)sub_3F468(80, 0, 0);
    if ( v7 != v2 )
    {
      a1[255] = v9;
      LOBYTE(v2) = v10;
      if ( v9 == 121 )
      {
        a1[258] = v4;
        a1[259] = v10;
      }
      else
      {
        a1[256] = v4;
        a1[257] = v10;
      }
    }
  }
  return (char)v2;
}

