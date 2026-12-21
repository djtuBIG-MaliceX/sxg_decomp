// sub_3E609 @ 0x3e609 size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E609(unsigned __int8 *a1)
{
  char result; // al

  result = a1[337];
  byte_E628A[1264 * a1[321] + 16 * (unsigned __int8)(a1[322] - 13)] = result;
  return result;
}

