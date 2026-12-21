// sub_108CA @ 0x108ca size 0x48
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __thiscall sub_108CA(int *this, int a2)
{
  struct _KMUTANT *v3; // ebp
  unsigned int i; // ebx

  v3 = (struct _KMUTANT *)(this + 107);
  *(this + 22) = a2;
  sub_12274(this + 107);
  for ( i = 0; i < *(this + 106); ++i )
    sub_1074A(*(_DWORD **)(*(this + 105) + 4 * i), *(this + 22));
  return sub_12288(v3);
}

