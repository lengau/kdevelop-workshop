# KDevelop Workshop Manager Plugin

## Overview
The KDevelop Workshop Manager Plugin provides an integrated interface within KDevelop to discover, manage, and execute predefined automated workflows, referred to as "workshops," for your projects.

Workshops are designed to handle complex, repetitive, or specialized tasks (e.g., code generation, specific build steps, external tool execution) that require a controlled lifecycle (launch, running, stopping). This plugin interfaces with the backend Workshop Daemon (workshopd) API to monitor workshop states, manage transitions, and stream the execution output directly into an integrated terminal view.

### Key Features
*   **Project Discovery:** Automatically lists available projects managed by KDevelop.
*   **Workshop Management:** Allows selection and listing of defined workshops for the active project.
*   **Lifecycle Control:** Provides controls to Start, Stop, or Launch a workshop, respecting its current operational state (e.g., Ready, Running, Stopped).
*   **Real-time Feedback:** Displays all workshop execution output and status updates in a dedicated, integrated terminal window.
*   **State Synchronization:** Automatically refreshes the list of workshops and updates control buttons based on the current state reported by the workshop daemon.

## Installation instructions

Make sure the project is configured to install to the directory of your choice:

In KDevelop, select the menu entry "Project" > "Open Configuration...",
then in the dialog choose the tab "CMake",
there select in the "Cache Values" list the entry with the name `CMAKE_INSTALL_PREFIX`
and ensure the correct path is set.

If you install to a custom directory, you need to extend the `QT_PLUGIN_PATH`
environment variable that KDevelop sees when it is started. The path to be added
is the "plugins" subdir, whose exact path depends on the operating system and
if that is a 64 bit or 32 bit one.
On Debian, Ubuntu & similar with a 64 bit system add:
    $my_install_prefix/lib/x86_64-linux-gnu/plugins
On openSUSE & similar with a 64 bit system add:
    $my_install_prefix/lib64/plugins
(where `$my_install_prefix` is the directory `CMAKE_INSTALL_PREFIX` is set to)

If you are unsure, check in the installation log the path to which the plugin is installed.

Example:
When CMAKE_INSTALL_PREFIX is set to "/home/userX/projects/mykdevplugin/" and
this is a Debian 64-bit system, open a console and enter:

    export QT_PLUGIN_PATH=$QT_PLUGIN_PATH:/home/userX/projects/mykdevplugin/lib/x86_64-linux-gnu/plugins

Then start KDevelop from that console:

    kdevelop

If everything went well, you should see "Hello world, my plugin is loaded!" printed in the console and find the plugin also listed in the dialog opened by the menu entry "Help" > "Loaded Plugins".