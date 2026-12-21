// sub_10C7A @ 0x10c7a size 0x76
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10C7A(_DWORD *this)
{
  struct _KMUTANT *v2; // ebp
  unsigned int i; // edi
  _DWORD *v4; // ecx
  void *v5; // eax

  v2 = (struct _KMUTANT *)(this + 107);
  sub_12274(this + 107);
  sub_109CA(this);
  for ( i = 0; i < *(this + 106); ++i )
  {
    v4 = *(_DWORD **)(*(this + 105) + 4 * i);
    if ( v4 != nullptr )
      ULI::`scalar deleting destructor'(v4, 1);
  }
  v5 = (void *)*(this + 105);
  *(this + 106) = 0;
  if ( v5 != nullptr )
  {
    ExFreePool(v5);
    *(this + 105) = 0;
  }
  *(this + 8) = 0;
  *(this + 9) = 0;
  *(this + 2) = 0;
  *(this + 3) = 0;
  sub_12288(v2);
  return 0;
}

