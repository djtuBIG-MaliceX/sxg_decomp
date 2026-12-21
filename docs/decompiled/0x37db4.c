// sub_37DB4 @ 0x37db4 size 0x1a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_37DB4(int a1)
{
  char result; // al

  if ( byte_CF194 == 65 )
  {
    result = ((unsigned __int8)byte_CF17B >> 1) + 64;
    byte_CF198 = result;
  }
  return result;
}

