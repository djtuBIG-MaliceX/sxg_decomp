// sub_3CC2E @ 0x3cc2e size 0x25
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3CC2E(int a1)
{
  return sub_32293(
           (int)&byte_CF260[288 * *(unsigned __int8 *)(a1 + 320)],
           byte_CF260[288 * *(unsigned __int8 *)(a1 + 320) + 106]);
}

