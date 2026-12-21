// sub_27E8E @ 0x27e8e size 0x2a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_27E8E(int a1)
{
  if ( sub_16220() != 0 )
    return 1000 * a1 * sub_27D12(3);
  else
    return 1000000 * a1;
}

