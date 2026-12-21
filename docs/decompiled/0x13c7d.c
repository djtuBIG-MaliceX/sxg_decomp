// sub_13C7D @ 0x13c7d size 0x1d
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__thiscall sub_13C7D(_DWORD *P, char a2)
{
  *P = &off_41968;
  if ( (a2 & 1) != 0 )
    ExFreePool(P);
  return P;
}

