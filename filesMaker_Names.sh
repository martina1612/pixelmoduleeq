#!/bin/bash

datasets=(
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339396.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339435.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339500.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339535.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339562.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339590.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339758.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339849.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00339957.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00340030.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00340072.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00340368.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00340453.physics_Main.merge.DAOD_IDTIDE.r13286_p4911_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00341294.physics_Main.merge.DAOD_IDTIDE.r13286_p4969_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00341312.physics_Main.merge.DAOD_IDTIDE.r13286_p4969_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00341419.physics_Main.merge.DAOD_IDTIDE.r13286_p4969_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00341534.physics_Main.merge.DAOD_IDTIDE.r13286_p4969_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00341615.physics_Main.merge.DAOD_IDTIDE.r13286_p4969_gta91.v00_pixelClusterNtuple.root"
    "/home/sravera/dEdxEqualization/data17/user.dario.data17_13TeV.00341649.physics_Main.merge.DAOD_IDTIDE.r13286_p4969_gta91.v00_pixelClusterNtuple.root"

)

# Navigate to the fileMaker directory                                                             
cd fileMaker/ || exit 1

# Process each directory                                                                          
for entry in "${datasets[@]}"; do
    if [ -d "$entry" ]; then
	echo "************************************************************"
	echo " Processing " $entry 
	echo "************************************************************"
        ./fileMaker "$entry" # Process the directory
    fi
done

