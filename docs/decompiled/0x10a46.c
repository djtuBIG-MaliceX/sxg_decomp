// sub_10A46 @ 0x10a46 size 0x58
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_10A46(_DWORD *this, int a2, unsigned int a3, int a4)
{
  struct _KMUTANT *v5; // edi
  int v6; // ebx
  int v7; // esi

  v5 = (struct _KMUTANT *)(this + 107);
  v6 = 0;
  sub_12274(this + 107);
  if ( (unsigned int)(a2 - 1) >= *(this + 106) || a3 > 0xF )
  {
    v6 = -2147024809;
  }
  else
  {
    v7 = *(this + 105);
    if ( v7 != 0 )
      v6 = sub_10758(*(_DWORD **)(v7 + 4 * (a2 - 1)), a3, a4);
  }
  sub_12288(v5);
  return v6;
}

