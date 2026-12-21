// sub_17F57 @ 0x17f57 size 0x2d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_17F57(int a1, int a2, int a3)
{
  _DWORD v4[6]; // [esp+0h] [ebp-18h] BYREF

  v4[0] = 0;
  v4[2] = 0;
  v4[4] = 0;
  v4[1] = a3;
  v4[3] = a2;
  return sub_17E79(a1, v4);
}

