// sub_3B415 @ 0x3b415 size 0x53
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B415(int a1)
{
  char v1; // al
  int v2; // ecx
  int result; // eax

  (**(void (__stdcall ***)(int))(a1 + 276))(a1);
  v1 = *(_BYTE *)(a1 + 312);
  *(_BYTE *)(a1 + 328) = 0;
  *(_BYTE *)(a1 + 311) += v1;
  sub_3B306(v2, a1);
  result = *(_DWORD *)(a1 + 276);
  if ( *(char *)(result + 12) >= 0 )
  {
    result += 16;
    ++*(_BYTE *)(a1 + 324);
    *(_DWORD *)(a1 + 276) = result;
  }
  else
  {
    *(_DWORD *)(a1 + 284) = sub_34EBC;
  }
  return result;
}

