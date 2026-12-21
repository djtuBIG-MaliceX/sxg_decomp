// sub_1F064 @ 0x1f064 size 0x95
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F064(unsigned __int16 a1, unsigned __int8 a2, unsigned __int16 a3, unsigned __int8 *a4)
{
  unsigned __int16 v4; // ax
  __int16 v5; // si
  __int16 v6; // di
  int v7; // ecx
  unsigned __int8 *v8; // edx
  int result; // eax

  v4 = sub_1EEB4(word_4B348[a3]);
  v5 = word_CBA90[*a4];
  v6 = v4 >> 1;
  v7 = ((unsigned __int8)byte_4B338[a1] * (unsigned __int16)word_4B330[a2]) >> 7;
  v8 = a4 + 2;
  word_CBA90[a4[1]] = v5 + v4;
  if ( (a2 & 1) != 0 )
  {
    word_CBA90[*v8] = v6 + v5 + v7;
  }
  else
  {
    word_CBA90[*v8] = v5 + v6;
    v5 += v7;
  }
  result = a4[3];
  word_CBA90[result] = v6 + v5;
  return result;
}

