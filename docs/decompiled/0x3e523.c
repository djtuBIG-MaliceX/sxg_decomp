// sub_3E523 @ 0x3e523 size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E523(unsigned __int8 *a1)
{
  char result; // al

  result = a1[332];
  byte_E6283[1264 * a1[321] + 16 * (unsigned __int8)(a1[322] - 13)] = result;
  return result;
}

