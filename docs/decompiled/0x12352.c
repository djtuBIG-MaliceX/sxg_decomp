// sub_12352 @ 0x12352 size 0x22
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
PVOID __stdcall sub_12352(PMDL MemoryDescriptorList)
{
  if ( (MemoryDescriptorList->MdlFlags & 5) != 0 )
    return MemoryDescriptorList->MappedSystemVa;
  else
    return MmMapLockedPagesSpecifyCache(MemoryDescriptorList, 0, MmCached, nullptr, 0, 0x10u);
}

