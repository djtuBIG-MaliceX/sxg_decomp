// sub_3E551 @ 0x3e551 size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E551(unsigned __int8 *a1)
{
  char result; // al

  result = a1[333];
  byte_E6284[1264 * a1[321] + 16 * (unsigned __int8)(a1[322] - 13)] = result;
  return result;
}

