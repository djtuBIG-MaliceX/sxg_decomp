// sub_1F2BB @ 0x1f2bb size 0xa8
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F2BB(unsigned __int8 a1, char a2)
{
  __int16 v2; // cx
  unsigned __int8 *v4; // eax

  v2 = 0;
  if ( a1 == 0xFF )
  {
    if ( a2 != 0 )
    {
      word_CBA88 = 0;
      word_CB926 = 0;
    }
    else
    {
      word_CB926 = 512 - dword_CB928;
      v2 = 512 - dword_CB9C0;
      word_CBA88 = 512 - dword_CBA8A;
    }
    word_CB9BE = v2;
    return sub_1F243(3u, byte_4C4E0);
  }
  else
  {
    v4 = &byte_4C4E0[a1];
    if ( a2 != 0 )
      word_CB910[*v4] = 0;
    else
      word_CB910[*v4] = 512 - word_CB910[(unsigned __int8)byte_4C4E3[a1]];
    return sub_1F243(1u, v4);
  }
}

