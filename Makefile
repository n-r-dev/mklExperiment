.PHONY: any,intel,tree-intel,tree-any,clean

clean: 
	del callMklGemmForIntelCore.exe callMklGemmForAnyCore.exe callMklGemmTreeForIntelCore.exe callMklGemmTreeForAnyCore.exe
intel:  callMklGemm.c
	icx /O3 /QxHost /Qmkl /openmp callMklGemm.c /o callMklGemmForIntelCore.exe

any:  callMklGemm.c
	icx /O3 /Qmkl /openmp callMklGemm.c /o callMklGemmForAnyCore.exe

tree-intel:  callMklGemmTree.c
	icx /O3 /QxHost /Qmkl /openmp callMklGemmTree.c /o callMklGemmTreeForIntelCore.exe 

tree-any:  callMklGemmTree.c
	icx /O3 /Qmkl /openmp callMklGemmTree.c /o callMklGemmTreeForAnyCore.exe 