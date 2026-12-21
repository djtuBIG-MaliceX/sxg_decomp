// sub_3C164 @ 0x3c164 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3C164(int a1, int a2)
{
  int v2; // eax
  int result; // eax

  v2 = sub_3C0B9((unsigned __int8 *)(a1 + 34), *(_BYTE *)(a2 + 1));
  LOWORD(v2) = (char)v2;
  result = 32 * v2;
  *(_WORD *)(a2 + 4) = result;
  return result;
}

