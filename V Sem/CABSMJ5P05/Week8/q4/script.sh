#!/bin/bash

ps -eo pid,comm,%cpu | awk '$3 > 5.0'