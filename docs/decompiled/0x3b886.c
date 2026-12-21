// sub_3B886 @ 0x3b886 size 0x23
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B886(int a1)
{
  int result; // eax

  byte_CF1DC = *(_BYTE *)(a1 + 313);
  result = sub_37932();
  *(_DWORD *)(a1 + 284) = sub_34EBC;
  return result;
}

