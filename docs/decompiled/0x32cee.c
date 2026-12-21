// sub_32CEE @ 0x32cee size 0x29
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_32CEE(__int16 a1)
{
  int result; // eax

  if ( (unsigned __int16)word_F4530 < 0x200u )
  {
    result = (unsigned __int16)word_F4530++;
    word_CED60[result] = a1;
  }
  return result;
}

