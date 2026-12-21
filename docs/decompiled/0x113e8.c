// sub_113E8 @ 0x113e8 size 0x13
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __thiscall sub_113E8(PVOID P)
{
  if ( --*((_WORD *)P + 46) == 0 )
    ExFreePool(P);
}

