# Main Makefile

#
# Allows me to run
#
# make pi (arguments)
# make barrier (arguments)
#
# without specifying the file
# I love global warming to make this specific file using an llm


.PHONY: pi

# Existing Pi logic
pi:
	$(MAKE) -f makefile-pi $(filter-out pi,$(MAKECMDGOALS))

# New Barrier logic
barrier:
	$(MAKE) -f makefile-barrier $(filter-out barrier,$(MAKECMDGOALS))

# New Avg logic
avg:
	$(MAKE) -f makefile-avg $(filter-out avg,$(MAKECMDGOALS))

bonus:
	$(MAKE) -f makefile-bonus $(filter-out bonus,$(MAKECMDGOALS))

# This allows you to pass arguments like 'make pi run' or 'make pi clean'
# It looks for the word 'pi' followed by another word (the sub-target)
%:
	@:

# Implementation to handle 'pi run', 'pi clean', etc.
# We check if 'pi' is the first goal, then treat the second goal as the sub-target
ifeq ($(firstword $(MAKECMDGOALS)),pi)
  PI_ARGS := $(wordlist 2,$(words $(MAKECMDGOALS)),$(MAKECMDGOALS))
  $(eval $(PI_ARGS):;@:)

  # When 'make pi <target>' is called, it executes makefile-pi with that target
  pi:
	$(MAKE) -f makefile-pi $(PI_ARGS)
endif
