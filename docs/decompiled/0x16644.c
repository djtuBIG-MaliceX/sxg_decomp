// sub_16644 @ 0x16644 size 0x35
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_16644(int a1, int a2)
{
  int result; // eax
  int v3; // ebx
  int v4; // edi
  int v5; // ecx

  result = 0;
  v3 = 4;
  v4 = a1 + 8 * a2;
  v5 = -a2;
  do
  {
    do
    {
      *(_DWORD *)(v4 + 8 * v5) = 0;
      *(_DWORD *)(v4 + 8 * v5++ + 4) = 0;
    }
    while ( v5 != 0 );
    v5 = -a2;
    v4 += 0x2000;
    --v3;
  }
  while ( v3 != 0 );
  return result;
}

