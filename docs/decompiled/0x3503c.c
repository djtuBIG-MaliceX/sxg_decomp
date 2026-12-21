// sub_3503C @ 0x3503c size 0x2c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_3503C(int a1)
{
  int v1; // eax
  void (__stdcall *v2)(int); // eax

  if ( *(_BYTE *)(a1 + 325) == 0 )
  {
    v1 = *(_DWORD *)(a1 + 268);
    if ( v1 != 0 )
    {
      v2 = *(void (__stdcall **)(int))(v1 + 4);
      if ( v2 != nullptr )
      {
        v2(a1);
        sub_34F2D((unsigned __int8 *)a1);
      }
    }
  }
}

