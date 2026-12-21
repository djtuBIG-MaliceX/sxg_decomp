// sub_109CA @ 0x109ca size 0x7c
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_109CA(_DWORD *this)
{
  struct _KMUTANT *v2; // ebx
  _DWORD *v3; // esi
  int v4; // eax

  v2 = (struct _KMUTANT *)(this + 107);
  sub_12274(this + 107);
  while ( 1 )
  {
    v3 = (_DWORD *)*(this + 6);
    if ( v3 == nullptr )
      break;
    *(this + 6) = *v3;
    *v3 = 0;
    sub_139EA(v3);
    v3[90] = 0;
    *v3 = *(this + 4);
    *(this + 4) = v3;
    if ( *((_QWORD *)v3 + 43) >= *((_QWORD *)this + 4) )
      v4 = v3[88] - v3[86];
    else
      v4 = v3[88] - *(this + 8);
    if ( v4 < 0 )
      v4 = 0;
    *(this + 11) += v4;
  }
  sub_12288(v2);
  return 0;
}

