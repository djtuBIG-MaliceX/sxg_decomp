// sub_32D17 @ 0x32d17 size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __fastcall sub_32D17(unsigned __int16 a1)
{
  __int16 result; // ax

  if ( word_F4530 != 0 )
  {
    result = word_CED60[(unsigned __int16)--word_F4530];
    word_CED60[a1] = result;
  }
  return result;
}

