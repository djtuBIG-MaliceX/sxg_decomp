// sub_3E4C7 @ 0x3e4c7 size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E4C7(unsigned __int8 *a1)
{
  char result; // al

  result = a1[330];
  byte_E6280[1264 * a1[321] + 16 * (unsigned __int8)(a1[322] - 13)] = result;
  return result;
}

