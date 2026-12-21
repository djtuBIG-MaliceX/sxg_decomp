// sub_1D08E @ 0x1d08e size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __usercall sub_1D08E@<ax>(__int16 a1@<ax>)
{
  if ( a1 >= 0 )
  {
    if ( a1 > 191 )
      a1 = 191;
  }
  else
  {
    a1 = 0;
  }
  return word_4BE88[2 * a1];
}

