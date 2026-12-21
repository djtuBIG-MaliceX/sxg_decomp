// sub_39199 @ 0x39199 size 0x29
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_39199(__int16 a1)
{
  int result; // eax

  if ( ++word_F5118 < 512 )
  {
    result = word_F5118;
    word_F4D18[word_F5118] = a1;
  }
  return result;
}

