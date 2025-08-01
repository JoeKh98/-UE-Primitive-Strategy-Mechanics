	###
echo 'Removing '"'Build'"' folder...' && \
rm -rf Build;
ret=$?
if [ $ret -ne 0 ]; then
        echo "Failed to remove '"'Build'"' folder."
		echo "Project clean failed."
		read -n 1 -s -r -p "Press any key to exit.";
		exit 1;
else
        echo "Done."
fi
echo;
mkdir Build;

	###
echo 'Removing '"'Binaries'"' folder...' && \
rm -rf Binaries;
ret=$?
if [ $ret -ne 0 ]; then
        echo "Failed to remove '"'Binaries'"' folder."
		echo "Project clean failed."
		read -n 1 -s -r -p "Press any key to exit.";
		exit 1;
else
        echo "Done."
fi
echo;

	###
echo 'Removing '"'Intermediate'"' folder...' && \
rm -rf Intermediate;
ret=$?
if [ $ret -ne 0 ]; then
	echo;
        echo "Failed to remove '"'Intermediate'"' folder."
		echo "Project clean failed."
		read -n 1 -s -r -p "Press any key to exit.";
		exit 1;
else
        echo "Done."
fi
echo;

	###
echo 'Removing '"'Saved'"' folder...' && \
rm -rf Saved;
ret=$?
if [ $ret -ne 0 ]; then
	echo;
        echo "Failed to remove '"'Saved'"' folder."
		echo "Project clean failed."
		read -n 1 -s -r -p "Press any key to exit.";
		exit 1;
else
        echo "Done."
fi
echo;

	###
echo 'Removing '"'DerivedDataCache'"' folder...' && \
rm -rf DerivedDataCache;
ret=$?
if [ $ret -ne 0 ]; then
	echo;
        echo "Failed to remove '"'DerivedDataCache'"' folder."
		echo "Project clean failed."
		read -n 1 -s -r -p "Press any key to exit.";
		exit 1;
else
        echo "Done."
fi
echo;

	###
echo 'Removing Visual Studio project files...' && \
rm -rf *.sln;
rm -rf .vs;
ret=$?
if [ $ret -ne 0 ]; then
	echo;
        echo "Failed to remove Visual Studio project files."
		echo "Project clean failed."
		read -n 1 -s -r -p "Press any key to exit.";
		exit 1;
else
        echo "Done."
fi
echo;

echo 'Project clean finished.' && \
##echo; 

read -n 1 -s -r -p "Press any key to exit.";