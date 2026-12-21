// sub_33782 @ 0x33782 size 0xe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_33782(char a1, int a2)
{
  *(_BYTE *)(a2 + 97) = a1;
  return a2;
}

