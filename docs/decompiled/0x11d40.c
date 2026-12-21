// sub_11D40 @ 0x11d40 size 0x2b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11D40(_DWORD *this)
{
  int v1; // edx

  *this = 0;
  sub_113FC(this + 1);
  *(_DWORD *)(v1 + 36) = 0;
  *(_WORD *)(v1 + 40) = 0;
  *(_WORD *)(v1 + 42) = 0;
  *(_BYTE *)(v1 + 46) = 0;
  *(_BYTE *)(v1 + 47) = 0;
  *(_BYTE *)(v1 + 44) = 0;
  *(_BYTE *)(v1 + 45) = 127;
  return v1;
}

