// sub_3E57F @ 0x3e57f size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E57F(unsigned __int8 *a1)
{
  char result; // al

  result = a1[334];
  byte_E6285[1264 * a1[321] + 16 * (unsigned __int8)(a1[322] - 13)] = result;
  return result;
}

