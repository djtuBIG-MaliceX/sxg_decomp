// sub_115B8 @ 0x115b8 size 0x47
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_115B8(struct _KMUTANT *this, unsigned int a2)
{
  struct _KMUTANT *v3; // ebp
  unsigned int i; // ebx
  _DWORD *j; // edi

  v3 = this + 8;
  *((_DWORD *)this + 63) = a2;
  sub_12274(this + 8);
  for ( i = 0; i < 0x1F; ++i )
  {
    for ( j = *((_DWORD **)&this->Header.Lock + i); j != nullptr; j = (_DWORD *)*j )
      sub_1159C(j, a2);
  }
  return sub_12288(v3);
}

