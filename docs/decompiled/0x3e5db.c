// sub_3E5DB @ 0x3e5db size 0x2e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3E5DB(unsigned __int8 *a1)
{
  char result; // al

  result = a1[336];
  byte_E6289[1264 * a1[321] + 16 * (unsigned __int8)(a1[322] - 13)] = result;
  return result;
}

