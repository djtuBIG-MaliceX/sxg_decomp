// sub_16679 @ 0x16679 size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16679(int a1, int a2, int a3)
{
  int v3; // ebx
  int v4; // esi
  int v5; // edi
  int v6; // ecx
  int result; // eax
  int v8; // edx

  v3 = 4;
  v4 = a1 + 8 * a3;
  v5 = a2 + 8 * a3;
  v6 = -a3;
  do
  {
    do
    {
      result = *(_DWORD *)(v4 + 8 * v6);
      v8 = *(_DWORD *)(v4 + 8 * v6 + 4);
      *(_DWORD *)(v5 + 8 * v6) = result;
      *(_DWORD *)(v5 + 8 * v6++ + 4) = v8;
    }
    while ( v6 != 0 );
    v6 = -a3;
    v4 += 0x2000;
    v5 += 0x2000;
    --v3;
  }
  while ( v3 != 0 );
  return result;
}

