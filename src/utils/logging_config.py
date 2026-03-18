import logging
import configparser
import os

def setup_logging(config_file='config/database.ini'):
    config = configparser.ConfigParser()
    config.read(config_file)
    log_level = config['logging']['level']
    log_file = config['logging']['file']
    numeric_level = getattr(logging, log_level.upper(), logging.INFO)

    logging.basicConfig(
        level=numeric_level,
        format='%(asctime)s - %(name)s - %(levelname)s - %(message)s',
        handlers=[
            logging.FileHandler(log_file),
            logging.StreamHandler()
        ]
    )

    logging.info("Logging configured successfully")