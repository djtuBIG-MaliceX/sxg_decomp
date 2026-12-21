// sub_395DE @ 0x395de size 0x5b
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_395DE(int a1)
{
  char result; // al

  sub_3431F(a1);
  *(_WORD *)(a1 + 268) = sub_34365(a1);
  *(_WORD *)(a1 + 270) = sub_34394(a1);
  *(_WORD *)(a1 + 272) = sub_343C3(a1);
  *(_WORD *)(a1 + 274) = sub_343F2(a1);
  *(_BYTE *)(a1 + 276) = sub_34421(a1);
  result = sub_3444E(a1);
  *(_BYTE *)(a1 + 277) = result;
  return result;
}

