// sub_3BF84 @ 0x3bf84 size 0xbd
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3BF84(_BYTE *a1, unsigned __int8 *a2, int a3)
{
  char *v3; // eax
  unsigned __int8 v4; // cl
  unsigned __int8 v5; // al
  unsigned __int8 v6; // al

  if ( a1[5] == 0 )
  {
    v4 = *(_BYTE *)(a3 + 3);
    goto LABEL_11;
  }
  if ( a1[139] != 0 )
  {
    v4 = a1[127];
LABEL_11:
    a1[120] = v4;
    goto LABEL_12;
  }
  v3 = (char *)&unk_D3A80 + 148 * *(__int16 *)(a3 + 2 * *(__int16 *)(a3 + 22) + 18);
  if ( a2[74] == 0 )
  {
    v4 = byte_510A0[(unsigned __int8)v3[115]];
    v5 = v3[120];
    if ( v4 >= v5 )
    {
      if ( v5 >= 2u )
        v4 = v5 - 1;
      else
        v4 = 1;
    }
    goto LABEL_11;
  }
  v6 = v3[120];
  a1[120] = v6;
  v4 = v6;
LABEL_12:
  if ( a2[32] != 0 )
  {
    v4 += (__int16)(36 * a2[32]) * (~v4 & 0x7F) / 256;
    if ( v4 > 0x7Fu )
      v4 = 127;
  }
  return byte_4F910[(unsigned __int8)byte_50D20[128 * a2[64] + v4]];
}

