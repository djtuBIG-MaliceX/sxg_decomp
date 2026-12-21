// sub_11B90 @ 0x11b90 size 0x2f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_11B90(_DWORD *this)
{
  int v1; // edx
  int v2; // edx
  int v3; // edx

  sub_111CE(this);
  sub_111CE((_DWORD *)(v1 + 32));
  sub_1109E((_DWORD *)(v2 + 64));
  *(_WORD *)(v3 + 92) = 0;
  *(_WORD *)(v3 + 94) = 0;
  *(_WORD *)(v3 + 30) = 0;
  *(_DWORD *)(v3 + 88) = 22050;
  return v3;
}

