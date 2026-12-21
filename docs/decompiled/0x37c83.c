// sub_37C83 @ 0x37c83 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37C83()
{
  char result; // al

  if ( byte_CF171 == 0 || byte_CF171 == 5 )
    result = byte_51440[(unsigned __int8)byte_CF174];
  else
    result = byte_514C0[(unsigned __int8)byte_CF174];
  byte_CF182 = result;
  return result;
}

