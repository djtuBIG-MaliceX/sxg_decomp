// sub_37791 @ 0x37791 size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char sub_37791()
{
  char result; // al

  result = byte_CF1C4;
  if ( (unsigned __int8)byte_CF1C4 < 0x40u )
    return sub_33546((int)&byte_CF260[288 * (unsigned __int8)byte_502C8[(unsigned __int8)byte_CF1C4]]);
  return result;
}

