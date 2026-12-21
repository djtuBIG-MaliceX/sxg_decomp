// sub_1EBDA @ 0x1ebda size 0xcc
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1EBDA(unsigned __int16 a1, __int16 a2, unsigned __int16 a3, unsigned __int8 *a4)
{
  char v4; // bl
  char v5; // al
  char v6; // bl
  unsigned __int8 v7; // cl
  int v8; // eax
  int v9; // edx
  char *v10; // eax
  unsigned __int8 v11; // bl
  int v12; // eax

  v4 = byte_4B530[a3];
  v5 = 0;
  if ( (unsigned __int8)v4 < 0x38u )
    v6 = 0;
  else
    v6 = v4 - 56;
  if ( a2 < 0 )
  {
    if ( a1 == 0 )
      goto LABEL_9;
    v10 = &byte_4B4D8[a1];
    v7 = *v10;
    v9 = (unsigned __int8)*(v10 - 1);
    v8 = (unsigned __int8)*v10;
  }
  else
  {
    v7 = byte_4B4D8[a1];
    v8 = (unsigned __int8)byte_4B4D9[a1];
    v9 = v7;
  }
  v5 = v7 + a2 * (v8 - v9) / 10;
LABEL_9:
  v11 = v5 + v6;
  word_CB910[*a4] = word_4BE8A[2 * v11];
  if ( v11 < 0xCBu )
  {
    LOWORD(v12) = word_4BE88[2 * v11];
    word_CB910[a4[1]] = v12;
    word_CB910[a4[2]] = v12;
  }
  else
  {
    word_CB910[a4[1]] = 255;
    v12 = a4[2];
    word_CB910[v12] = 255;
  }
  return v12;
}

