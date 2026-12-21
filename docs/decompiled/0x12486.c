// sub_12486 @ 0x12486 size 0x4c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __thiscall sub_12486(char *this)
{
  _DWORD **v1; // eax
  _DWORD *v2; // ecx

  sub_123DE(this, 0x7FFFFFFF);
  if ( --dword_5734C == 0 )
  {
    v1 = (_DWORD **)P;
    if ( P != nullptr )
    {
      while ( *v1 != nullptr )
      {
        v2 = *v1;
        *v1 = (_DWORD *)**v1;
        *v2 = 0;
        ExFreePool(v2);
        v1 = (_DWORD **)P;
      }
      ExFreePool(v1);
      P = nullptr;
    }
  }
}

