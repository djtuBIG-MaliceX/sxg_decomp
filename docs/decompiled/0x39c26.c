// sub_39C26 @ 0x39c26 size 0x95
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_39C26(_BYTE *a1, int a2)
{
  unsigned __int8 i; // bl
  int v4; // eax
  _BYTE *v5; // eax
  char result; // al

  for ( i = 0; i < 0x4Fu; ++i )
  {
    v4 = sub_39E97(a2);
    v5 = (_BYTE *)sub_39FA5(v4, i + 13);
    *a1 = *v5;
    a1[1] = v5[1];
    a1[2] = v5[2];
    a1[3] = v5[3];
    a1[4] = v5[4];
    a1[5] = v5[5];
    a1[6] = v5[6];
    a1[7] = v5[7];
    a1[8] = v5[8];
    a1[8] = v5[8];
    a1[10] = v5[10];
    a1[9] = v5[9];
    a1[11] = v5[11];
    a1[12] = v5[12];
    a1[13] = v5[13];
    a1[14] = v5[14];
    result = v5[15];
    a1[15] = result;
    a1 += 16;
  }
  return result;
}

