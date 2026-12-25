# party files are run through trainerproc, which is a tool that converts party data to an output file
# matching the current trainer .h formatting

AUTO_GEN_TARGETS += src/data/trainers.h
AUTO_GEN_TARGETS += src/data/trainers_frlg.h
AUTO_GEN_TARGETS += src/data/trainers_tourmaline.h
AUTO_GEN_TARGETS += src/data/battle_partners.h
AUTO_GEN_TARGETS += test/battle/trainer_control.h
AUTO_GEN_TARGETS += test/battle/partner_control.h
AUTO_GEN_TARGETS += src/data/debug_trainers.h

%.h: %.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@ -i $< -

# Tourmaline: the big tables of trainers hold pointers, so that an empty place costs almost nothing (see GetTrainerData)
src/data/trainers.h src/data/trainers_frlg.h src/data/trainers_tourmaline.h: %.h: %.party $(TRAINERPROC)
	$(CPP) $(CPPFLAGS) -traditional-cpp - < $< | $(TRAINERPROC) -o $@ -i $< -
	@sed -i 's/^    {$$/    \&(const struct Trainer) {/' $@

# Tourmaline: new trainers get their numbers by themselves
include/constants/opponents_tourmaline.h: src/data/trainers_tourmaline.party dev_scripts/tourmaline/trainer_ids.py
	python3 dev_scripts/tourmaline/trainer_ids.py
