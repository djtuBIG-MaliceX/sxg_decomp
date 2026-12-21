// sub_391C2 @ 0x391c2 size 0x27
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 sub_391C2()
{
  if ( word_F5118 < 0 )
    return -1;
  return word_F4D18[word_F5118--];
}

