// sub_31EF5 @ 0x31ef5 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 sub_31EF5()
{
  unsigned __int8 result; // al

  result = 51;
  while ( byte_E8A20[result] != 0 )
  {
    if ( ++result >= 0xFBu )
      return -6;
  }
  byte_E8A20[result] = 1;
  return result;
}

