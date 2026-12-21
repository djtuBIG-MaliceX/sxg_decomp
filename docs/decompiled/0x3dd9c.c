// sub_3DD9C @ 0x3dd9c size 0x39
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3DD9C(unsigned __int8 *a1)
{
  char result; // al

  byte_CF269[288 * a1[320]] = a1[353];
  result = a1[354];
  byte_CF26A[288 * a1[320]] = result;
  return result;
}

