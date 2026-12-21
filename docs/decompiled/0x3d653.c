// sub_3D653 @ 0x3d653 size 0x1f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_3D653(int a1)
{
  char result; // al
  unsigned __int8 v2; // [esp+8h] [ebp+8h]

  v2 = *(_BYTE *)(a1 + 330);
  result = v2;
  if ( v2 < 8u )
    return sub_39D3B(v2);
  return result;
}

