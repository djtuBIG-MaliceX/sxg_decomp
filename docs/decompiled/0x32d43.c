// sub_32D43 @ 0x32d43 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_32D43(__int16 a1)
{
  __int16 result; // ax
  unsigned __int16 v2; // cx

  result = word_F4530;
  v2 = 0;
  if ( word_F4530 != 0 )
  {
    while ( word_CED60[v2] != a1 )
    {
      if ( ++v2 >= (unsigned __int16)word_F4530 )
        return result;
    }
    return sub_32D17(v2);
  }
  return result;
}

