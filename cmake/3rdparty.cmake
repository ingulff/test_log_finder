# ᛝ
#-----------------------------------------------------------------------------------------------------------------------------------------
# 3rdparty config helpers
#-----------------------------------------------------------------------------------------------------------------------------------------

macro(config_instructions)
    message(FATAL_ERROR "1) Create 3rdparty_config.cmake file if no exist\n"
            "2) Define following path variables that are used for building: \n"
            "BOOST_INCLUDE - include directory for boost headers\n"
            "SSL_INSTALL_PATH" - ss; install directory
            )
endmacro()

# other helpers

#-----------------------------------------------------------------------------------------------------------------------------------------
# 3rdparty config
#-----------------------------------------------------------------------------------------------------------------------------------------

#other configs