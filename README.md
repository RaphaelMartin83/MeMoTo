# MeMoTo

MeMoTo for MErgeable MOdeling TOol is yet another modeling tool focused on DevOps issues.

![Class diagram sample](doc/ClassDiagramSample.png)

Please note that this program is in it's early development stages and has flows and issues. My opinion is that it's already usable in production by a dev team but the team has to be trained.

## Principles

- Text file based, readable and writable from text editors to solve conflicts and understand diffs in a pull request.
- Simple GUI: I didn't want one of those modeling tools leaving you a quarter of your screen to see what you draw.
- Pluggable: Json files are saved, read it with a code generator? Easy.
- Versioned files: `FormatVersion` is written in each file. A file from a more recent format is refused instead of being misread.
- LightWeight: C++ over Qt for cross platform code
- No project file: Link between diagrams are made with environment variables, no project file to easily integrate to CI/CD

## Use case

Let's assume you are developing a critical/complex system and need code to be generated from design. Design should not be different than code and should be manageable through branches and pull requests.

## How to use it

### Simple GUI comes with a few shortcuts to know:

- left click to select, right click to perform action
- Switch between diagrams with ctrl+tab
- Switch between tools with F1, F2 etc... up to F12
- Save with ctrl+s
- Save as with ctrl+shift+s
- load with ctrl+o
- undo with ctrl+z
- redo with ctrl+shift+z
- Copy/paste with ctrl+c and ctrl+v
- share with ctrl+space
- open new diagram with ctrl+n
- find into diagram with ctrl+f
- export to svg or mermaid with ctrl+p
- import a mermaid file with the menu Edit > Import mermaid...

### MeMoTo can also be run with commands

MeMoTo opens the file given as argument. If it is a mermaid file (.mmd), it is imported: saving asks for a .memoto file, so the mermaid one is not modified.

- --help
- --version
- --output-svg (headless print svg from diagram and close)
- --output-mermaid (headless export to a [mermaid](https://mermaid.js.org) file from diagram and close)
- --import-mermaid (adds the diagram of a mermaid file and opens on it, can be used with the outputs, for instance to make a svg from mermaid)
- --default-diagram (since a class can have multiple diagram types, opens MeMoTo on the desired diagram)
- --focus-on (searchs for the first occurence of the given value and opens MeMoTo to quickly find something)

Note: The sharing feature works like when hosting a videogame. The person with de best connection should be the one hosting if possible. Everybody shall be under the same subnet (VPN works).

### Mermaid

Class diagrams and state machines can be exported to mermaid, and imported from it. A mermaid file which is imported then exported again keeps its meaning, but not its exact text: the order of the lines and the spaces may change.

What MeMoTo does not display is kept in the .memoto file and written back at export: styles, `classDef`, `cssClass`, links and callbacks, title and configuration, directions, accessibility texts and comments.

#### Export

Mermaid computes its own layout and does not have everything, so:

- Positions, sizes and paths are lost
- Names of choices are not displayed, they are only in the identifiers
- Stereotypes of transitions are not exported, as they are not displayed by MeMoTo either
- Classes hiding their content are exported without it
- Classes contained by another class are linked to it by a line named "contains"
- Entry states are exported as states
- Empty namespaces are not exported, mermaid refuses them
- Attributes are written before methods

#### Import

What is imported is added below the current diagram, and can be undone. Mermaid files have no positions, so MeMoTo computes a layout. Then, everything can be moved. Some paths are forced to go round the other items: use "auto route" in their configuration if they do not fit anymore.

- Lines named "contains" put a class into another one, when it is possible
- Identifiers with a dash or a dot are exported with underscores, and keep their name as a label
- The lines MeMoTo does not understand are ignored, and listed once the file is imported

# How to add a diagram type

- See doc/MeMoTo.memoto
- You can use the QtCreator project file or use cmake directly
- This project uses Qt6 framework
- You need to implement I_DiagramContainer
- You need to be composed of a toolbox, itself implementing I_ToolBox
- Check SMDiagramScene and SMToolBoxScene for an example
- Model holds the data of the items, as saved in the files. It only needs Qt Core and must not include any other folder (checked by TestModelDependencies)
- Your items own a model which inherits from ItemModel, check ChoiceModel and ChoiceGraphicsItem for an example
- Add the types of your items to ItemTypes and to DiagramModel::createItem, otherwise they are not loaded. DiagramModel is a whole diagram, without graphics
- Engine is the base of the other folders and must not include them, except Model: it uses interfaces instead (checked by TestEngineDependencies)
- You can create your tools and items implementing I_Tool and the item type you want
- If mermaid has your type of diagram, inherit from I_MermaidExporter and implement toMermaid(), check StateMermaidExporter for an example. To import it, inherit from I_MermaidImporter and implement fromMermaid(), check StateMermaidImporter: DiagramLayout places the items. What mermaid has and your items do not is kept in ItemModel::m_Mermaid and DiagramModel::m_Mermaid (keys are in MermaidData): I_MermaidImporter::fillItem() reads it, I_MermaidExporter::addStyle() and addComments() write it back. Mermaid only includes Model (checked by TestMermaidDependencies)
- Plug your diagram into MeMoToApplication::createDiagrams() method, you're good to go!

# How to build
- On windows, nothing exists yet, you need to install Qt and compile yourself, sorry!
- On linux, download the x86_64 or ARM64 AppImage from the releases page.
- To build locally, run the matching native-architecture image:
  - x86_64: `docker run -v my_memoto_repo:/var/mmt ghcr.io/raphaelmartin83/memoto_linux_x86_64`
  - ARM64: `docker run -v my_memoto_repo:/var/mmt ghcr.io/raphaelmartin83/memoto_linux_arm64`
  - If you don't have access to the docker image, build the Qt toolchain from [toolchains/Dockerfile](toolchains/Dockerfile), then build the matching image using `toolchains/linux/<arch>/Dockerfile`.

## macOS

The macOS application is compiled, packaged and signed from linux, no Mac is needed:

```sh
docker build -t memoto_macosx -f toolchains/macosx/Dockerfile toolchains/macosx/
docker run --rm -v my_memoto_repo:/var/mmt memoto_macosx
```

This writes `MeMoTo-macos.zip` in the repository. [toolchains/macosx/build.sh](toolchains/macosx/build.sh) does the following:

1. Compiles MeMoTo for Intel and Apple processors, then gathers both in a single `MeMoTo.app`
2. Copies Qt into the application with macdeployqt
3. Signs the application with [rcodesign](https://github.com/indygreg/apple-platform-rs), which does the same job as Apple's codesign but runs on linux
4. Compresses the application. There is no .dmg because the tool which creates them only exists on macOS

The github action does the same on each pull request, and adds the file to the release when a tag `v*` is pushed.

### Signature

The signature is "ad-hoc": it is free and needs no Apple account. It proves that the application was not modified, but not who made it. This is why macOS asks the users to approve MeMoTo the first time they open it.

Removing this warning requires the [Apple Developer Program](https://developer.apple.com/programs/) (99 USD per year). With it, in [toolchains/macosx/build.sh](toolchains/macosx/build.sh):

1. Create a "Developer ID Application" certificate, exported as a .p12 file, and an App Store Connect API key, converted with `rcodesign encode-app-store-connect-api-key`
2. Replace the signature with `rcodesign sign --for-notarization --p12-file <certificate.p12> --p12-password-file <password file> MeMoTo.app`
3. Then, before compressing the application, send it to Apple with `rcodesign notary-submit --api-key-file <key.json> --staple MeMoTo.app`

These steps were not tested. Never commit the certificate, its password or the key: use the secrets of github.

# How to install

- On windows, MeMoTo is static so you just download and run the executable file.
- On macOS 11 or newer, Intel or Apple processor:
  - Download `MeMoTo-macos.zip` from the releases page, open it and move MeMoTo to your Applications folder.
  - Open MeMoTo. The first time, macOS refuses because MeMoTo is not registered at Apple: close the message.
  - Go to System Settings > Privacy & Security, click on "Open Anyway" next to the message about MeMoTo, and confirm with your password. The button disappears after about an hour: open MeMoTo again to get it back.
  - On macOS 14 or older, you can also right click on MeMoTo and choose Open.
- On linux based distributions:
  - MeMoTo is an appimage so you just download and run the appimage.
  - You can also use [appman](https://github.com/ivan-hc/AppMan) and install memoto with command: appman -i memoto

# What is planed

- Usability: svg generation path asking
