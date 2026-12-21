// sub_3B306 @ 0x3b306 size 0x19
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __fastcall sub_3B306(int a1, int a2)
{
  int result; // eax
  void (__stdcall *v3)(int); // ecx

  result = *(_DWORD *)(a2 + 276);
  v3 = *(void (__stdcall **)(int))(result + 4);
  if ( v3 != nullsub_6 )
  {
    result = *(unsigned __int8 *)(result + 8);
    *(_DWORD *)(a2 + 4 * result) = v3;
  }
  return result;
}

