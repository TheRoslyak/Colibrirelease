file(REMOVE_RECURSE
  "ColibriSocket/Main.qml"
  "ColibriSocket/qml/ClientsView.qml"
  "ColibriSocket/qml/DataView.qml"
)

# Per-language clean rules from dependency scanning.
foreach(lang )
  include(CMakeFiles/ColibriServer_tooling.dir/cmake_clean_${lang}.cmake OPTIONAL)
endforeach()
