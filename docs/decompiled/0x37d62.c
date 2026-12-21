// sub_37D62 @ 0x37d62 size 0x1e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37D62(int a1)
{
  char result; // al

  if ( byte_CF180[0] <= 4u )
  {
    result = byte_51438[(unsigned __int8)byte_CF172];
    byte_CF186 = result;
  }
  return result;
}

