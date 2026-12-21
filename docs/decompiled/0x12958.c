// sub_12958 @ 0x12958 size 0x20
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_12958(_DWORD *this, char a2)
{
  sub_125BA(this);
  if ( (a2 & 1) != 0 )
    ExFreePool(this - 1);
  return this - 1;
}

