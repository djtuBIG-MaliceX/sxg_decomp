// sub_3BA64 @ 0x3ba64 size 0x49
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3BA64(int a1)
{
  int result; // eax

  result = a1;
  switch ( *(_BYTE *)(a1 + 313) )
  {
    case 4:
      *(_DWORD *)(a1 + 284) = sub_3B98F;
      break;
    case 9:
      *(_DWORD *)(a1 + 284) = sub_3B847;
      break;
    case 0xA:
      *(_DWORD *)(a1 + 284) = sub_3B818;
      break;
    default:
      *(_DWORD *)(a1 + 284) = sub_34EBC;
      break;
  }
  return result;
}

